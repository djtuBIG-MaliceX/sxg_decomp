// sub_3DE9B @ 0x3de9b size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3DE9B(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF2B2[result] = *(_BYTE *)(a1 + 361);
  return result;
}

