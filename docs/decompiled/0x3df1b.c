// sub_3DF1B @ 0x3df1b size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3DF1B(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF299[result] = *(_BYTE *)(a1 + 365);
  return result;
}

