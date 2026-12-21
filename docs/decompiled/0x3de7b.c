// sub_3DE7B @ 0x3de7b size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3DE7B(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF270[result] = *(_BYTE *)(a1 + 360);
  return result;
}

