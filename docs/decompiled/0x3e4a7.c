// sub_3E4A7 @ 0x3e4a7 size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3E4A7(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF2BF[result] = *(_BYTE *)(a1 + 336);
  return result;
}

