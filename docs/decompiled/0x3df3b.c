// sub_3DF3B @ 0x3df3b size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3DF3B(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF275[result] = *(_BYTE *)(a1 + 330);
  return result;
}

