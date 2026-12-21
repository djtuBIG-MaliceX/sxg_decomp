// sub_30174 @ 0x30174 size 0x1f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_30174(int a1, int a2)
{
  int v2; // eax

  v2 = sub_2FE98(a1, a2);
  return *(_DWORD *)(sub_2FC8E(a1, *(_DWORD *)(v2 + 12)) + 76);
}

