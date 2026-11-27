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

// MP4File low level IO support

u_int64_t MP4File::GetPosition(FILE* pFile)
{
	if (m_useExternalIO)
	{
		return m_externalGetPosition(m_externalIOHandle);
	}

	if (m_memoryBuffer == NULL) {
		if (pFile == NULL) {
			ASSERT(m_pFile);
			pFile = m_pFile;
		}

		fpos_t fpos;
		if (fgetpos(pFile, &fpos) < 0) {
			return (u_int64_t)-1;
		}
		uint64_t ret;
		FPOS_TO_VAR(fpos, uint64_t, ret);
		return ret;
	} else {
		return m_memoryBufferPosition;
	}
}

int MP4File::SetPosition(u_int64_t pos, FILE* pFile)
{
	if (m_useExternalIO)
	{
		if (m_externalSetPosition(pos, m_externalIOHandle) < 0)
		{
			return -1;
		}
		return 0;
	}

	if (m_memoryBuffer == NULL) {
		if (pFile == NULL) {
			ASSERT(m_pFile);
			pFile = m_pFile;
		}

		fpos_t fpos;
		VAR_TO_FPOS(fpos, pos);
		if (fsetpos(pFile, &fpos) < 0) {
			return -1;
		}
	} else {
		if (pos >= m_memoryBufferSize) {
		  //		  abort();
			return -1;
		}
		m_memoryBufferPosition = pos;
	}
	return 0;
}

u_int64_t MP4File::GetSize()
{
	if (m_useExternalIO)
	{
		return m_externalGetSize(m_externalIOHandle);
	}

	if (m_mode == 'w') {
		// we're always positioned at the end of file in write mode
		// except for short intervals in ReadSample and FinishWrite routines
		// so we rely on the faster approach of GetPosition()
		// instead of flushing to disk, and then stat'ing the file
		m_fileSize = GetPosition();
	} // else read mode, fileSize was determined at Open()

	return m_fileSize;
}

#line 105
u_int32_t MP4File::ReadBytes(u_int8_t* pBytes, u_int32_t numBytes, FILE* pFile)
{
	u_int32_t ret = 0;

	// handle degenerate cases
	if (numBytes == 0) {
		return 0;
	}

	ASSERT(pBytes);
	WARNING(m_numReadBits > 0);

	if (m_useExternalIO)
	{
		return m_externalRead(pBytes, numBytes, m_externalIOHandle);
	}

	if (pFile == NULL) {
		pFile = m_pFile;
	}
	ASSERT(pFile);

	if (m_memoryBuffer == NULL) {
		ret = fread(pBytes, 1, numBytes, pFile);
		if (ret != numBytes) {
			if (feof(pFile)) {
				return (u_int32_t)-1;
			} else {
				return ret;
			}
		}
	} else {
		if (m_memoryBufferPosition + numBytes > m_memoryBufferSize) {
			return (u_int32_t)-1;
		}
		memcpy(pBytes, &m_memoryBuffer[m_memoryBufferPosition], numBytes);
		m_memoryBufferPosition += numBytes;
	}
	return numBytes;
}

u_int32_t MP4File::PeekBytes(u_int8_t* pBytes, u_int32_t numBytes, FILE* pFile)
{
	int64_t pos = GetPosition(pFile);
	ReadBytes(pBytes, numBytes, pFile);
	SetPosition(pos, pFile);
	return numBytes;
}

#line 160
void MP4File::EnableMemoryBuffer(u_int8_t* pBytes, u_int64_t numBytes)
{
	ASSERT(m_memoryBuffer == NULL);

	if (pBytes) {
		m_memoryBuffer = pBytes;
		m_memoryBufferSize = numBytes;
	} else {
		if (numBytes) {
			m_memoryBufferSize = numBytes;
		} else {
			m_memoryBufferSize = 4096;
		}
		m_memoryBuffer = (u_int8_t*)MP4Malloc(m_memoryBufferSize);
	}
	m_memoryBufferPosition = 0;
}

void MP4File::DisableMemoryBuffer(u_int8_t** ppBytes, u_int64_t* pNumBytes)
{
	ASSERT(m_memoryBuffer != NULL);

	if (ppBytes) {
		*ppBytes = m_memoryBuffer;
	}
	if (pNumBytes) {
		*pNumBytes = m_memoryBufferPosition;
	}

	m_memoryBuffer = NULL;
	m_memoryBufferSize = 0;
	m_memoryBufferPosition = 0;
}

void MP4File::WriteBytes(u_int8_t* pBytes, u_int32_t numBytes, FILE* pFile)
{
	ASSERT(m_numWriteBits == 0 || m_numWriteBits >= 8);

	if (pBytes == NULL || numBytes == 0) {
		return;
	}

	if (m_memoryBuffer == NULL) {
		if (pFile == NULL) {
			ASSERT(m_pFile);
			pFile = m_pFile;
		}

		u_int32_t rc = fwrite(pBytes, 1, numBytes, pFile);
		if (rc != numBytes) {
			return;
		}
	} else {
		if (m_memoryBufferPosition + numBytes > m_memoryBufferSize) {
			m_memoryBufferSize = 2 * (m_memoryBufferSize + numBytes);
			m_memoryBuffer = (u_int8_t*)
				MP4Realloc(m_memoryBuffer, m_memoryBufferSize);
		}
		memcpy(&m_memoryBuffer[m_memoryBufferPosition], pBytes, numBytes);
		m_memoryBufferPosition += numBytes;
	}
}

#line 229
bool MP4File::ReadUInt(u_int8_t size, u_int64_t* value)
{
	u_int8_t value8;
	u_int16_t value16;
	u_int32_t value32;
	u_int64_t value64;

	switch (size) {
	case 1:
		if (ReadUInt8(&value8)) {
			*value = value8;
			return true;
		}
		return false;
	case 2:
		if (ReadUInt16(&value16)) {
			*value = value16;
			return true;
		}
		return false;
	case 3:
		if (ReadUInt24(&value32)) {
			*value = value32;
			return true;
		}
		return false;
	case 4:
		if (ReadUInt32(&value32)) {
			*value = value32;
			return true;
		}
		return false;
	case 8:
		if (ReadUInt64(&value64)) {
			*value = value64;
			return true;
		}
		return false;
	default:
		ASSERT(false);
		return false;
	}
}

void MP4File::WriteUInt(u_int64_t value, u_int8_t size)
{
	switch (size) {
	case 1:
		WriteUInt8(value);
	case 2:
		WriteUInt16(value);
	case 3:
		WriteUInt24(value);
	case 4:
		WriteUInt32(value);
	case 8:
		WriteUInt64(value);
	default:
		ASSERT(false);
	}
}

bool MP4File::ReadUInt8(u_int8_t* value)
{
	if (ReadBytes(value, 1) == 1) {
		return true;
	}
	return false;
}

void MP4File::WriteUInt8(u_int8_t value)
{
	WriteBytes(&value, 1);
}

bool MP4File::ReadUInt16(u_int16_t* value)
{
	u_int8_t data[2];
	if (ReadBytes(&data[0], 2) == 2) {
		*value = ((data[0] << 8) | data[1]);
		return true;
	}
	return false;
}

void MP4File::WriteUInt16(u_int16_t value)
{
	u_int8_t data[2];
	data[0] = (value >> 8) & 0xFF;
	data[1] = value & 0xFF;
	WriteBytes(data, 2);
}

bool MP4File::ReadUInt24(u_int32_t* value)
{
	u_int8_t data[3];
	if (ReadBytes(&data[0], 3) == 3) {
		*value = ((data[0] << 16) | (data[1] << 8) | data[2]);
		return true;
	}
	return false;
}

void MP4File::WriteUInt24(u_int32_t value)
{
	u_int8_t data[3];
	data[0] = (value >> 16) & 0xFF;
	data[1] = (value >> 8) & 0xFF;
	data[2] = value & 0xFF;
	WriteBytes(data, 3);
}

bool MP4File::ReadUInt32(u_int32_t* value)
{
	u_int8_t data[4];
	if (ReadBytes(&data[0], 4) == 4) {
		*value = ((data[0] << 24) | (data[1] << 16) | (data[2] << 8) | data[3]);
		return true;
	}
	return false;
}

void MP4File::WriteUInt32(u_int32_t value)
{
	u_int8_t data[4];
	data[0] = (value >> 24) & 0xFF;
	data[1] = (value >> 16) & 0xFF;
	data[2] = (value >> 8) & 0xFF;
	data[3] = value & 0xFF;
	WriteBytes(data, 4);
}

bool MP4File::ReadUInt64(u_int64_t* value)
{
	u_int8_t data[8];
	u_int64_t result = 0;
	u_int64_t temp;

	if (ReadBytes(&data[0], 8) == 8) {
		for (int i = 0; i < 8; i++) {
			temp = data[i];
			result |= temp << ((7 - i) * 8);
		}
		*value = result;
		return true;
	}
	return false;
}

void MP4File::WriteUInt64(u_int64_t value)
{
	u_int8_t data[8];

	for (int i = 7; i >= 0; i--) {
		data[i] = value & 0xFF;
		value >>= 8;
	}
	WriteBytes(data, 8);
}

bool MP4File::ReadFixed16(float* value)
{
	u_int8_t iPart;
	u_int8_t fPart;

	if (!ReadUInt8(&iPart))
	{
		return false;
	}
	if (!ReadUInt8(&fPart))
	{
		return false;
	}

	*value = iPart + (((float)fPart) / 0x100);
	return true;
}

bool MP4File::WriteFixed16(float value)
{
	if (value >= 0x100) {
		return false;
	}

	u_int8_t iPart = (u_int8_t)value;
	u_int8_t fPart = (u_int8_t)((value - iPart) * 0x100);

	WriteUInt8(iPart);
	WriteUInt8(fPart);
	return true;
}

bool MP4File::ReadFixed32(float* value)
{
	u_int16_t iPart;
	u_int16_t fPart;

	if (!ReadUInt16(&iPart))
	{
		return false;
	}
	if (!ReadUInt16(&fPart))
	{
		return false;
	}

	*value = iPart + (((float)fPart) / 0x10000);
	return true;
}

bool MP4File::WriteFixed32(float value)
{
	if (value >= 0x10000) {
		return false;
	}

	u_int16_t iPart = (u_int16_t)value;
	u_int16_t fPart = (u_int16_t)((value - iPart) * 0x10000);

	WriteUInt16(iPart);
	WriteUInt16(fPart);
	return true;
}

bool MP4File::ReadFloat(float* value)
{
	union {
		float f;
		u_int32_t i;
	} u;

	if (!ReadUInt32(&u.i))
	{
		return false;
	}
	*value = u.f;
	return true;
}

void MP4File::WriteFloat(float value)
{
	union {
		float f;
		u_int32_t i;
	} u;

	u.f = value;
	WriteUInt32(u.i);
}

bool MP4File::ReadString(char* value)
{
	u_int32_t length = 0;
	u_int32_t alloced = 64;
	char* data = (char*)MP4Malloc(alloced);

	do {
		if (length == alloced) {
			data = (char*)MP4Realloc(data, alloced * 2);
		}
		if (ReadBytes((u_int8_t*)&data[length], 1) != 1)
		{
			return false;
		}
		length++;
	} while (data[length - 1] != 0);

	data = (char*)MP4Realloc(data, length);
	value = data;
	return true;
}

void MP4File::WriteString(char* string)
{
	if (string == NULL) {
		static u_int8_t zero = 0;
		WriteBytes(&zero, 1);
	} else {
		WriteBytes((u_int8_t*)string, strlen(string) + 1);
	}
}

bool MP4File::ReadCountedString(char* value, u_int8_t charSize, bool allowExpandedCount)
{
	u_int8_t charLength;
	if (allowExpandedCount) {
		u_int8_t b;
		charLength = 0;
		do {
			if (!ReadUInt8(&b))
			{
				value = NULL;
				return false;
			}
			charLength += b;
		} while (b == 255);
	} else {
		if (!ReadUInt8(&charLength))
		{
			value = NULL;
			return false;
		}
	}

	u_int32_t byteLength = charLength * charSize;
	char* data = (char*)MP4Malloc(byteLength + 1);
	if (byteLength > 0) {
		ReadBytes((u_int8_t*)data, byteLength);
	}
	data[byteLength] = '\0';
	value = data;
	return true;
}

bool MP4File::WriteCountedString(char* string,
	u_int8_t charSize, bool allowExpandedCount)
{
	u_int32_t byteLength;
	if (string) {
		byteLength = strlen(string);
	} else {
		byteLength = 0;
	}
	u_int32_t charLength = byteLength / charSize;

	if (allowExpandedCount) {
		while (charLength >= 0xFF) {
			WriteUInt8(0xFF);
			charLength -= 0xFF;
		}
		WriteUInt8(charLength);
	} else {
		if (charLength > 255) {
			return false;
		}
		WriteUInt8(charLength);
	}

	if (byteLength > 0) {
		WriteBytes((u_int8_t*)string, byteLength);
	}
	return true;
}

#line 580
bool MP4File::ReadBits(u_int8_t numBits, u_int64_t* value)
{
	ASSERT(numBits > 0);
	ASSERT(numBits <= 64);

	u_int64_t bits = 0;

	for (u_int8_t i = numBits; i > 0; i--) {
		if (m_numReadBits == 0) {
			if (ReadBytes(&m_bufReadBits, 1) != 1)
			{
				return false;
			}
			m_numReadBits = 8;
		}
		bits = (bits << 1) | ((m_bufReadBits >> (--m_numReadBits)) & 1);
	}

	*value = bits;
	return true;
}

void MP4File::FlushReadBits()
{
	// eat any remaining bits in the read buffer
	m_numReadBits = 0;
}

#line 609
void MP4File::WriteBits(u_int64_t bits, u_int8_t numBits)
{
	ASSERT(numBits <= 64);

	for (u_int8_t i = numBits; i > 0; i--) {
		m_bufWriteBits |=
			(((bits >> (i - 1)) & 1) << (8 - ++m_numWriteBits));

		if (m_numWriteBits == 8) {
			FlushWriteBits();
		}
	}
}

void MP4File::PadWriteBits(u_int8_t pad)
{
	if (m_numWriteBits) {
		WriteBits(pad ? 0xFF : 0x00, 8 - m_numWriteBits);
	}
}

void MP4File::FlushWriteBits()
{
	if (m_numWriteBits > 0) {
		WriteBytes(&m_bufWriteBits, 1);
		m_numWriteBits = 0;
		m_bufWriteBits = 0;
	}
}

u_int32_t MP4File::ReadMpegLength()
{
	u_int32_t length = 0;
	u_int8_t numBytes = 0;
	u_int8_t b;

	do {
		if (!ReadUInt8(&b))
		{
			return 0;
		}
		length = (length << 7) | (b & 0x7F);
		numBytes++;
	} while ((b & 0x80) && numBytes < 4);

	return length;
}

bool MP4File::WriteMpegLength(u_int32_t value, bool compact)
{
	if (value > 0x0FFFFFFF) {
		return false;
	}

	int8_t numBytes;

	if (compact) {
		if (value <= 0x7F) {
			numBytes = 1;
		} else if (value <= 0x3FFF) {
			numBytes = 2;
		} else if (value <= 0x1FFFFF) {
			numBytes = 3;
		} else {
			numBytes = 4;
		}
	} else {
		numBytes = 4;
	}

	int8_t i = numBytes;
	do {
		i--;
		u_int8_t b = (value >> (i * 7)) & 0x7F;
		if (i > 0) {
			b |= 0x80;
		}
		WriteUInt8(b);
	} while (i > 0);
	return true;
}
