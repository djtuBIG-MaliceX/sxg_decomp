// sub_3149E @ 0x3149e size 0x67
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_3149E(int a1)
{
  _DWORD *v1; // eax
  _DWORD *v2; // edi
  int v3; // eax
  int v4; // eax

  v1 = **(_DWORD ***)(a1 + 92);
  if ( v1 != nullptr )
  {
    do
    {
      v2 = (_DWORD *)v1[5];
      sub_27F17(v1);
      ++dword_E8B1C;
      v1 = v2;
    }
    while ( v2 != nullptr );
  }
  sub_27F17(*(void **)(a1 + 92));
  ++dword_E8B1C;
  v3 = *(_DWORD *)(a1 + 96);
  if ( v3 != 0 )
    *(_DWORD *)(v3 + 100) = *(_DWORD *)(a1 + 100);
  else
    dword_E8A0C = *(_DWORD *)(a1 + 100);
  v4 = *(_DWORD *)(a1 + 100);
  if ( v4 != 0 )
    *(_DWORD *)(v4 + 96) = *(_DWORD *)(a1 + 96);
  sub_27F17((void *)a1);
  ++dword_E8B1C;
}

