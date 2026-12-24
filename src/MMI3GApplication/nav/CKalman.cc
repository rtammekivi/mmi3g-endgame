/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc _ZN7CKalmanILi5EEC2Ev=0x0937a44c _ZN7CKalmanILi6EEC2Ev=0x0937b79c _ZTV7CKalmanILi5EE=0x09a1b654 _ZTV7CKalmanILi6EE=0x09a1b848 _ZN7CKalmanILi5EE7correctEiff=0x0937ab24 _ZN7CKalmanILi6EE7correctEiff=0x0937d1e4 _ZN7CKalmanILi5EE6addRowEii=0x0937ae8c _ZN7CKalmanILi5EE9addColumnEii=0x0937af5c _ZN7CKalmanILi5EE8takeWorkEv=0x0937af28 _ZN7CKalmanILi6EE6addRowEii=0x0937e300 _ZN7CKalmanILi6EE9addColumnEii=0x0937e3e8 _ZN7CKalmanILi6EE8takeWorkEv=0x0937e3b0 */
#include "CKalman_templates.h"

extern template class CKalman<5>;
extern template class CKalman<6>;

template CKalman<5>::CKalman();
template CKalman<6>::CKalman();
template void CKalman<5>::correct(int row, float innovation, float variance);
template void CKalman<6>::correct(int row, float innovation, float variance);
template void CKalman<5>::addRow(int row, int column);
template void CKalman<5>::addColumn(int row, int column);
template void CKalman<5>::takeWork();
template void CKalman<6>::addRow(int row, int column);
template void CKalman<6>::addColumn(int row, int column);
template void CKalman<6>::takeWork();
