// sub_30C82 @ 0x30c82 size 0x41
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_30C82(int *a1)
{
  int v1; // eax
  int v2; // eax

  sub_15EC0(a1[2]);
  v1 = a1[8];
  if ( v1 != 0 )
    *(_DWORD *)(v1 + 36) = a1[9];
  else
    dword_E8B24 = a1[9];
  v2 = a1[9];
  if ( v2 != 0 )
    *(_DWORD *)(v2 + 32) = a1[8];
  sub_27F17(a1);
  ++dword_E8B1C;
}

