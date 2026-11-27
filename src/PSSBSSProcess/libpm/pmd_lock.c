/* cflags: -gcc=nto2.95 -O -fno-function-cse -nopad */
#include <errno.h>
#include <pthread.h>
#include <sys/neutrino.h>
#include <sys/pm.h>

int pmd_lock_exclusive(pmd_attr_t *pmd)
{
	int ret;

	if ((ret = pthread_sleepon_lock()) != EOK)
		return ret;
	while ((pmd->lock_flag & _PMD_LOCK_EX) || pmd->lock_sh) {
		pmd->want_ex++;
		ret = pthread_sleepon_wait(&pmd->want_ex);
		pmd->want_ex--;
		if (ret != EOK) {
			pthread_sleepon_unlock();
			return ret;
		}
	}
	pmd->lock_flag |= _PMD_LOCK_EX;
	return pthread_sleepon_unlock();
}

int pmd_unlock_exclusive(pmd_attr_t *pmd)
{
	int ret;

	if ((ret = pthread_sleepon_lock()) != EOK)
		return ret;
	pmd->lock_flag &= ~_PMD_LOCK_EX;
	if (pmd->want_ex)
		ret = pthread_sleepon_signal(&pmd->want_ex);
	else if (pmd->lock_flag & _PMD_WANT_SH)
		ret = pthread_sleepon_broadcast(&pmd->lock_sh);
	if (ret != EOK) {
		pthread_sleepon_unlock();
		return ret;
	}
	return pthread_sleepon_unlock();
}

int pmd_lock_shared(pmd_attr_t *pmd)
{
	int ret;

	if ((ret = pthread_sleepon_lock()) != EOK)
		return ret;
	while ((pmd->lock_flag & _PMD_LOCK_EX) || pmd->want_ex) {
		if ((ret = pthread_sleepon_wait(&pmd->lock_sh)) != EOK) {
			pthread_sleepon_unlock();
			return ret;
		}
	}
	pmd->lock_sh++;
	return pthread_sleepon_unlock();
}

int pmd_unlock_shared(pmd_attr_t *pmd)
{
	int ret;

	if ((ret = pthread_sleepon_lock()) != EOK)
		return ret;
	if (--pmd->lock_sh == 0 && pmd->want_ex)
		ret = pthread_sleepon_signal(&pmd->want_ex);
	if (ret != EOK) {
		pthread_sleepon_unlock();
		return ret;
	}
	return pthread_sleepon_unlock();
}

int pmd_lock_upgrade(pmd_attr_t *pmd)
{
	int ret;

	if ((ret = pthread_sleepon_lock()) != EOK)
		return ret;
	pmd->lock_sh--;
	while ((pmd->lock_flag & _PMD_LOCK_EX) || pmd->lock_sh) {
		pmd->want_ex++;
		ret = pthread_sleepon_wait(&pmd->want_ex);
		pmd->want_ex--;
		if (ret != EOK) {
			pthread_sleepon_unlock();
			return ret;
		}
	}
	pmd->lock_flag |= _PMD_LOCK_EX;
	return pthread_sleepon_unlock();
}

int pmd_lock_downgrade(pmd_attr_t *pmd)
{
	int ret;

	if ((ret = pthread_sleepon_lock()) != EOK)
		return ret;
	pmd->lock_flag &= ~_PMD_LOCK_EX;
	pmd->lock_sh++;
	if (pmd->lock_flag & _PMD_WANT_SH)
		ret = pthread_sleepon_broadcast(&pmd->lock_sh);
	if (ret != EOK) {
		pthread_sleepon_unlock();
		return ret;
	}
	return pthread_sleepon_unlock();
}

void pmd_confirm(pmd_attr_t *pmd, int error)
{
	if (error == EOK) {
		pmd->cur_attr = pmd->new_attr;
		pmd->cur_flags = pmd->new_flags;
		if (PM_POWER_MODE(pmd->cur_attr->mode) == PM_MODE_ACTIVE)
			pmd->last_active = pmd->cur_attr->mode;
	} else {
		pmd->new_attr = pmd->cur_attr;
		pmd->new_flags = pmd->cur_flags;
	}
	if (pm_valid_hdl(pmd->hdl)) {
		struct {
			_Uint16t type;
			_Uint16t combine_len;
			_Uint16t mgrid;
			_Uint16t subtype;
			_Uint32t cmd;
			_Int32t mode;
			_Uint32t seqno;
			_Uint32t rsvd[5];
		} msg = { 0x113, sizeof msg, 20, 13, 2 };

		msg.mode = pmd->cur_attr->mode;
		msg.seqno = pmd->seqno;

		MsgSend(pmd->hdl.coid, &msg, sizeof msg, 0, 0);
	}
}
