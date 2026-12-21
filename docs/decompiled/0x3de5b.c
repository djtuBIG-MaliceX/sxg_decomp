// sub_3DE5B @ 0x3de5b size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3DE5B(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF26F[result] = *(_BYTE *)(a1 + 359);
  return result;
}

