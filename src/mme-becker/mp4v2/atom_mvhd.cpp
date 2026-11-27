/*
 * The contents of this file are subject to the Mozilla Public
 * License Version 1.1 (the "License"); you may not use this file
 * except in compliance with the License. You may obtain a copy of
 * the License at http://www.mozilla.org/MPL/
 * 
 * Software distributed under the License is distributed on an "AS
 * IS" basis, WITHOUT WARRANTY OF ANY KIND, either express or
 * implied. See the License for the specific language governing
 * rights and limitations under the License.
 * 
 * The Original Code is MPEG4IP.
 * 
 * The Initial Developer of the Original Code is Cisco Systems Inc.
 * Portions created by Cisco Systems Inc. are
 * Copyright (C) Cisco Systems Inc. 2001.  All Rights Reserved.
 * 
 * Contributor(s): 
 *		Dave Mackie		dmackie@cisco.com
 */

#include "mp4common.h"

MP4MvhdAtom::MP4MvhdAtom() 
	: MP4Atom("mvhd")
{
	AddVersionAndFlags();
}

bool MP4MvhdAtom::AddProperties(u_int8_t version) 
{
	if (version == 1) {
		if (!AddProperty( /* 2 */
			new MP4Integer64Property("creationTime")))
		{
			return false;
		}
		if (!AddProperty( /* 3 */
			new MP4Integer64Property("modificationTime")))
		{
			return false;
		}
	} else {
		if (!AddProperty( /* 2 */
			new MP4Integer32Property("creationTime")))
		{
			return false;
		}
		if (!AddProperty( /* 3 */
			new MP4Integer32Property("modificationTime")))
		{
			return false;
		}
	}

	if (!AddProperty( /* 4 */
		new MP4Integer32Property("timeScale")))
	{
		return false;
	}

	if (version == 1) {
		if (!AddProperty( /* 5 */
			new MP4Integer64Property("duration")))
		{
			return false;
		}
	} else {
		if (!AddProperty( /* 5 */
			new MP4Integer32Property("duration")))
		{
			return false;
		}
	}

	MP4Float32Property* pProp;

	pProp = new MP4Float32Property("rate");
	pProp->SetFixed32Format();
	if (!AddProperty(pProp))
	{
		return false;
	} /* 6 */

	pProp = new MP4Float32Property("volume");
	pProp->SetFixed16Format();
	if (!AddProperty(pProp))
	{
		return false;
	} /* 7 */

	if (!AddReserved("reserved1", 70))
	{
		return false;
	} /* 8 */

	if (!AddProperty( /* 9 */
		new MP4Integer32Property("nextTrackId")))
	{
		return false;
	}

	return true;
}

bool MP4MvhdAtom::Generate()
{
	u_int8_t version = m_pFile->Use64Bits(GetType()) ? 1 : 0;
	SetVersion(version);
	if (!AddProperties(version))
	{
		return false;
	}

	if (!MP4Atom::Generate())
	{
		return false;
	}

	// set creation and modification times
	MP4Timestamp now = MP4GetAbsTimestamp();
	if (version == 1) {
		((MP4Integer64Property*)m_pProperties[2])->SetValue(now);
		((MP4Integer64Property*)m_pProperties[3])->SetValue(now);
	} else {
		((MP4Integer32Property*)m_pProperties[2])->SetValue(now);
		((MP4Integer32Property*)m_pProperties[3])->SetValue(now);
	}

	((MP4Integer32Property*)m_pProperties[4])->SetValue(1000);

	((MP4Float32Property*)m_pProperties[6])->SetValue(1.0);
	((MP4Float32Property*)m_pProperties[7])->SetValue(1.0);

	// property reserved has non-zero fixed values
	static u_int8_t reserved[70] = {
		0x00, 0x00, 
		0x00, 0x00, 0x00, 0x00, 
		0x00, 0x00, 0x00, 0x00, 
		0x00, 0x01, 0x00, 0x00, 
		0x00, 0x00, 0x00, 0x00, 
		0x00, 0x00, 0x00, 0x00, 
		0x00, 0x00, 0x00, 0x00, 
		0x00, 0x01, 0x00, 0x00, 
		0x00, 0x00, 0x00, 0x00, 
		0x00, 0x00, 0x00, 0x00, 
		0x00, 0x00, 0x00, 0x00, 
		0x40, 0x00, 0x00, 0x00, 
		0x00, 0x00, 0x00, 0x00, 
		0x00, 0x00, 0x00, 0x00, 
		0x00, 0x00, 0x00, 0x00, 
		0x00, 0x00, 0x00, 0x00, 
		0x00, 0x00, 0x00, 0x00, 
		0x00, 0x00, 0x00, 0x00, 
	};
	m_pProperties[8]->SetReadOnly(false);
	((MP4BytesProperty*)m_pProperties[8])->
		SetValue(reserved, sizeof(reserved));
	m_pProperties[8]->SetReadOnly(true);

	// set next track id
	((MP4Integer32Property*)m_pProperties[9])->SetValue(1);

	return true;
}

bool MP4MvhdAtom::Read() 
{
	/* read atom version */
	if (!ReadProperties(0, 1))
	{
		return false;
	}

	/* need to create the properties based on the atom version */
	if (!AddProperties(GetVersion()))
	{
		return false;
	}

	/* now we can read the remaining properties */
	if (!ReadProperties(1))
	{
		return false;
	}

	return Skip();	// to end of atom
}
