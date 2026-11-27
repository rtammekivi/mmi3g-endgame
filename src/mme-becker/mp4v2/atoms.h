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
 * Copyright (C) Cisco Systems Inc. 2001 - 2005.  All Rights Reserved.
 *
 * 3GPP features implementation is based on 3GPP's TS26.234-v5.60,
 * and was contributed by Ximpo Group Ltd.
 *
 * Portions created by Ximpo Group Ltd. are
 * Copyright (C) Ximpo Group Ltd. 2003, 2004.  All Rights Reserved.
 *
 * Contributor(s): 
 *		Dave Mackie		dmackie@cisco.com
 *              Ximpo Group Ltd.                mp4v2@ximpo.com
 *              Bill May                wmay@cisco.com
 */

#ifndef __MP4_ATOMS_INCLUDED__
#define __MP4_ATOMS_INCLUDED__

// declare all the atom subclasses
// i.e. spare us atom_xxxx.h for all the atoms
//
// The majority of atoms just need their own constructor declared
// Some atoms have a few special needs
// A small minority of atoms need lots of special handling

class MP4RootAtom : public MP4Atom {
public:
	MP4RootAtom();
	void BeginWrite(bool use64 = false);
	void Write();
	void FinishWrite(bool use64 = false);

	void BeginOptimalWrite();
	void FinishOptimalWrite();

protected:
	u_int32_t GetLastMdatIndex();
	void WriteAtomType(const char* type, bool onlyOne);
};

/***********************************************************************
 * Common atom classes - standard for anything that just contains atoms
 * and non-maleable properties, treftype and url
 ***********************************************************************/
class MP4StandardAtom : public MP4Atom {
 public:
  MP4StandardAtom(const char *name);
};

class MP4TrefTypeAtom : public MP4Atom {
public:
	MP4TrefTypeAtom(const char* type);
	bool Read();
};

class MP4UrlAtom : public MP4Atom {
public:
	MP4UrlAtom(const char *type="url ");
	bool Read();
	void Write();
};

/***********************************************************************
 * Sound and Video atoms - use the generic atoms when possible
 * (MP4SoundAtom and MP4VideoAtom)
 ***********************************************************************/
class MP4SoundAtom : public MP4Atom {
 public:
  MP4SoundAtom(const char *atomid);
  bool Generate();
  bool Read();
protected:
  void AddProperties(u_int8_t version);
};

class MP4VideoAtom : public MP4Atom {
 public:
  MP4VideoAtom(const char *atomid);
  bool Generate();
};

class MP4AmrAtom : public MP4Atom {
 public:
  MP4AmrAtom(const char *type);
  bool Generate();
};

// H.264 atoms

class MP4Avc1Atom : public MP4Atom {
 public:
  MP4Avc1Atom();
  bool Generate();
};

class MP4AvcCAtom : public MP4Atom {
 public:
  MP4AvcCAtom();
  bool Generate();
};



class MP4D263Atom : public MP4Atom {
 public:
  MP4D263Atom();
  bool Generate();
  void Write();
};
 
class MP4DamrAtom : public MP4Atom {
 public: 
  MP4DamrAtom();
  bool Generate();
};

class MP4EncaAtom : public MP4Atom {
public:
        MP4EncaAtom();
        bool Generate();
};

class MP4EncvAtom : public MP4Atom {
public:
        MP4EncvAtom();
        bool Generate();
};

class MP4Mp4aAtom : public MP4Atom {
public:
	MP4Mp4aAtom();
	bool Generate();
};

class MP4Mp4sAtom : public MP4Atom {
public:
	MP4Mp4sAtom();
	bool Generate();
};

class MP4Mp4vAtom : public MP4Atom {
public:
	MP4Mp4vAtom();
	bool Generate();
};


class MP4S263Atom : public MP4Atom {
 public:
  MP4S263Atom();
  bool Generate();
};
 
 
 
/************************************************************************
 * Specialized Atoms
 ************************************************************************/

class MP4DataAtom : public MP4Atom {
public:
    MP4DataAtom();
    bool Read();
};

class MP4DrefAtom : public MP4Atom {
public:
	MP4DrefAtom();
	bool Read();
};

class MP4ElstAtom : public MP4Atom {
public:
	MP4ElstAtom();
	bool Generate();
	bool Read();
protected:
	bool AddProperties(u_int8_t version);
};

class MP4FreeAtom : public MP4Atom {
public:
	MP4FreeAtom();
	bool Read();
	void Write();
};

class MP4FtypAtom : public MP4Atom {
public:
	MP4FtypAtom();
	bool Generate();
	bool Read();
};

class MP4HdlrAtom : public MP4Atom {
public:
	MP4HdlrAtom();
	bool Read();
};

class MP4HinfAtom : public MP4Atom {
public:
	MP4HinfAtom();
	bool Generate();
};

class MP4HntiAtom : public MP4Atom {
public:
	MP4HntiAtom();
	bool Read();
};


class MP4MdatAtom : public MP4Atom {
public:
	MP4MdatAtom();
	bool Read();
	void Write();
};

class MP4MdhdAtom : public MP4Atom {
public:
	MP4MdhdAtom();
	bool Generate();
	bool Read();
protected:
	bool AddProperties(u_int8_t version);
};

class MP4MeanAtom : public MP4Atom {
public:
    MP4MeanAtom();
    bool Read();
};

class MP4MvhdAtom : public MP4Atom {
public:
	MP4MvhdAtom();
	bool Generate();
	bool Read();
protected:
	bool AddProperties(u_int8_t version);
};

class MP4NameAtom : public MP4Atom {
public:
    MP4NameAtom();
    bool Read();
};

class MP4RtpAtom : public MP4Atom {
public:
	MP4RtpAtom();
	bool Generate();
	bool Read();
	void Write();

protected:
	bool AddPropertiesStsdType();
	bool AddPropertiesHntiType();

	bool GenerateStsdType();
	bool GenerateHntiType();

	bool ReadStsdType();
	bool ReadHntiType();

	void WriteHntiType();
};

class MP4SdpAtom : public MP4Atom {
public:
	MP4SdpAtom();
	bool Read();
	void Write();
};

class MP4SmiAtom : public MP4Atom {
 public:
  MP4SmiAtom(void);
  bool Read();
};

class MP4StblAtom : public MP4Atom {
public:
	MP4StblAtom();
	bool Generate();
};

class MP4StdpAtom : public MP4Atom {
public:
	MP4StdpAtom();
	bool Read();
};

class MP4StscAtom : public MP4Atom {
public:
	MP4StscAtom();
	bool Read();
};

class MP4StsdAtom : public MP4Atom {
public:
	MP4StsdAtom();
	bool Read();
};

class MP4StszAtom : public MP4Atom {
public:
	MP4StszAtom();
	bool Read();
	void Write();
};

class MP4TfhdAtom : public MP4Atom {
public:
	MP4TfhdAtom();
	bool Read();
protected:
	bool AddProperties(u_int32_t flags);
};

class MP4TkhdAtom : public MP4Atom {
public:
	MP4TkhdAtom();
	bool Generate();
	bool Read();
protected:
	bool AddProperties(u_int8_t version);
};
class MP4TrunAtom : public MP4Atom {
public:
	MP4TrunAtom();
	bool Read();
protected:
	bool AddProperties(u_int32_t flags);
};

class MP4UdtaAtom : public MP4Atom {
public:
	MP4UdtaAtom();
	bool Read();
};

class MP4UrnAtom : public MP4Atom {
public:
	MP4UrnAtom();
	bool Read();
};
class MP4VmhdAtom : public MP4Atom {
public:
	MP4VmhdAtom();
	bool Generate();
};

class MP4HrefAtom : public MP4Atom {
 public:
  MP4HrefAtom();
  bool Generate(void);
};

#endif /* __MP4_ATOMS_INCLUDED__ */
