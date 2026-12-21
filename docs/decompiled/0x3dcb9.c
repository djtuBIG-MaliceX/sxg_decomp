// sub_3DCB9 @ 0x3dcb9 size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3DCB9(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF297[result] = *(_BYTE *)(a1 + 347);
  return result;
}

