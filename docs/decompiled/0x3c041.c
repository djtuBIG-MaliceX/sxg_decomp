// sub_3C041 @ 0x3c041 size 0x21
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3C041(int a1, int a2)
{
  unsigned __int8 v2; // al

  v2 = *(_BYTE *)(a2 + 3);
  *(_BYTE *)(a1 + 120) = v2;
  return byte_4F910[(unsigned __int8)byte_50DA0[v2]];
}

