// sub_3DDFB @ 0x3ddfb size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3DDFB(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF26C[result] = *(_BYTE *)(a1 + 356);
  return result;
}

