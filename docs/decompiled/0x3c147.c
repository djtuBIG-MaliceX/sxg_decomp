// sub_3C147 @ 0x3c147 size 0x1d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3C147(int a1, int a2)
{
  char result; // al

  result = 2 * sub_3C0B9((unsigned __int8 *)(a1 + 56), *(_BYTE *)(a2 + 1));
  *(_BYTE *)(a2 + 8) = result;
  return result;
}

