// sub_16824 @ 0x16824 size 0x34
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_DWORD *__userpurge sub_16824@<eax>(_DWORD *result@<eax>, int a2)
{
  if ( a2 != 1 && (result[25] != 0 || result[24] != 0 || result[23] != 0) )
  {
    result[6] &= ~0x40u;
  }
  else
  {
    result[6] |= 0x40u;
    result[79] = 0;
    result[78] = 0;
    result[5] = 0;
  }
  return result;
}

