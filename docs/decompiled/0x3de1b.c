// sub_3DE1B @ 0x3de1b size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3DE1B(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF26D[result] = *(_BYTE *)(a1 + 357);
  return result;
}

