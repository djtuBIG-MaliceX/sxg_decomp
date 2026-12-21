// sub_3DE3B @ 0x3de3b size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3DE3B(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF26E[result] = *(_BYTE *)(a1 + 358);
  return result;
}

