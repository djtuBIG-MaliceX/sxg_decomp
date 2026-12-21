// sub_3DEFB @ 0x3defb size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3DEFB(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF273[result] = *(_BYTE *)(a1 + 364);
  return result;
}

