// sub_2FF17 @ 0x2ff17 size 0x30
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
BOOL __stdcall sub_2FF17(int a1, int a2)
{
  int v2; // eax
  int v3; // eax

  v2 = sub_2FE98(a1, a2);
  return v2 != 0 && (v3 = *(_DWORD *)(v2 + 12)) != 0 && *(_DWORD *)(a1 + *(_DWORD *)(a1 + 4 * v3 + 16)) != 0;
}

