// sub_3E0E7 @ 0x3e0e7 size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3E0E7(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF282[result] = *(_BYTE *)(a1 + 336);
  return result;
}

