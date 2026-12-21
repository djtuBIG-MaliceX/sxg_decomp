// sub_3470E @ 0x3470e size 0x32
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3470E(int a1)
{
  int v1; // edi
  __int16 v2; // ax

  v1 = *(_DWORD *)(a1 + 36);
  v2 = sub_34365(v1);
  return sub_345DA(v2 + *(_WORD *)(a1 + 18) + *(_WORD *)(v1 + 280), *(_BYTE *)(a1 + 143));
}

