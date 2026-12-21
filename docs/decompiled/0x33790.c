// sub_33790 @ 0x33790 size 0x1a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_33790(int a1, int a2)
{
  *(_BYTE *)(a2 + 193) = a1;
  return sub_342BA(a2, 84, a1);
}

