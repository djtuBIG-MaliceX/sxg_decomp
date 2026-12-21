// sub_3DB53 @ 0x3db53 size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3DB53(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF28C[result] = *(_BYTE *)(a1 + 336);
  return result;
}

