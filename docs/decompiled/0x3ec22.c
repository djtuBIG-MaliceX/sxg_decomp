// sub_3EC22 @ 0x3ec22 size 0x39
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_BYTE *__userpurge sub_3EC22@<eax>(_BYTE *result@<eax>, unsigned __int16 a2@<dx>, char a3)
{
  _BYTE *v3; // ecx

  v3 = off_53F6C[(unsigned __int8)byte_52998[(unsigned __int8)byte_CF194]][a2];
  result[316] = *v3;
  result[318] = v3[1];
  result[327] = a3;
  return result;
}

