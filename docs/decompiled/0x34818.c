// sub_34818 @ 0x34818 size 0x87
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_34818(int a1)
{
  int v1; // ebx
  __int16 v2; // di
  _DWORD *v3; // esi
  int v4; // eax
  int v5; // edi

  if ( *(_BYTE *)(a1 + 7) != 0 )
  {
    v5 = sub_3AF5F(*(_BYTE *)(a1 + 1), *(_BYTE *)(a1 + 2), *(_BYTE *)(a1 + 3));
    sub_347E9((_BYTE *)a1, v5);
    LOBYTE(v4) = sub_34740(a1, v5);
  }
  else
  {
    nullsub_6(a1);
    *(_DWORD *)(a1 + 232) = sub_3F468(*(_BYTE *)(a1 + 1), *(_BYTE *)(a1 + 2), *(_BYTE *)(a1 + 3));
    sub_3F514(a1);
    v1 = *(_DWORD *)(a1 + 232);
    v2 = 0;
    v3 = (_DWORD *)(a1 + 236);
    do
    {
      v4 = sub_3AFF8(v1, v2);
      *v3 = v4;
      ++v2;
      ++v3;
    }
    while ( v2 < 2 );
  }
  return v4;
}

