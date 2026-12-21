// sub_33D50 @ 0x33d50 size 0x32
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_BYTE *__usercall sub_33D50@<eax>(_BYTE *result@<eax>)
{
  result[179] &= 0xF8u;
  result[182] &= 0xFCu;
  result[176] &= 0xF8u;
  result[178] = 127;
  result[177] = 127;
  result[175] = 127;
  result[174] = 127;
  return result;
}

