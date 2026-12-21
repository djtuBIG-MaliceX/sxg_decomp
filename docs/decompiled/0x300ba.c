// sub_300BA @ 0x300ba size 0x1f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_300BA(int a1, int a2)
{
  int v2; // eax

  v2 = sub_2FE98(a1, a2);
  return *(_DWORD *)(sub_2FC8E(a1, *(_DWORD *)(v2 + 12)) + 52);
}

