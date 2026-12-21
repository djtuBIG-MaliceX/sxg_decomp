// sub_3EACA @ 0x3eaca size 0x39
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_BYTE *__userpurge sub_3EACA@<eax>(_BYTE *result@<eax>, unsigned __int16 a2@<dx>, char a3)
{
  _BYTE *v3; // ecx

  v3 = off_53F48[(unsigned __int8)byte_52918[(unsigned __int8)byte_CF180[0]]][a2];
  result[316] = *v3;
  result[318] = v3[1];
  result[327] = a3;
  return result;
}

