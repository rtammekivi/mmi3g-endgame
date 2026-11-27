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

MP4MdhdAtom::MP4MdhdAtom() 
	: MP4Atom("mdhd") 
{
	AddVersionAndFlags();
}

bool MP4MdhdAtom::AddProperties(u_int8_t version) 
{
	if (version == 1) {
		if (!AddProperty(
			new MP4Integer64Property("creationTime")))
		{
			return false;
		}
		if (!AddProperty(
			new MP4Integer64Property("modificationTime")))
		{
			return false;
		}
	} else {
		if (!AddProperty(
			new MP4Integer32Property("creationTime")))
		{
			return false;
		}
		if (!AddProperty(
			new MP4Integer32Property("modificationTime")))
		{
			return false;
		}
	}

	if (!AddProperty(
		new MP4Integer32Property("timeScale")))
	{
		return false;
	}

	if (version == 1) {
		if (!AddProperty(
			new MP4Integer64Property("duration")))
		{
			return false;
		}
	} else {
		if (!AddProperty(
			new MP4Integer32Property("duration")))
		{
			return false;
		}
	}

	if (!AddProperty(
		new MP4Integer16Property("language")))
	{
		return false;
	}
	if (!AddReserved("reserved", 2))
	{
		return false;
	}

	return true;
}

bool MP4MdhdAtom::Generate()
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

	return true;
}

bool MP4MdhdAtom::Read() 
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
