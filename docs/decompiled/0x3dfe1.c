// sub_3DFE1 @ 0x3dfe1 size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3DFE1(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF27B[result] = *(_BYTE *)(a1 + 335);
  return result;
}

