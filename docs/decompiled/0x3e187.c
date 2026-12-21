// sub_3E187 @ 0x3e187 size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3E187(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF287[result] = *(_BYTE *)(a1 + 335);
  return result;
}

