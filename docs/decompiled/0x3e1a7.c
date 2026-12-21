// sub_3E1A7 @ 0x3e1a7 size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3E1A7(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF288[result] = *(_BYTE *)(a1 + 336);
  return result;
}

