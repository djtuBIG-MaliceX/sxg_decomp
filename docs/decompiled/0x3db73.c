// sub_3DB73 @ 0x3db73 size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3DB73(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF28D[result] = *(_BYTE *)(a1 + 337);
  return result;
}

