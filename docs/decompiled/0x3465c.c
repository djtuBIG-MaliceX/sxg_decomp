// sub_3465C @ 0x3465c size 0x72
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3465C(int a1, int a2)
{
  int v2; // eax
  char v3; // dl
  unsigned __int8 v4; // cl
  char v5; // cl
  __int16 v6; // ax
  __int16 v8; // [esp+Ch] [ebp+8h]

  v2 = *(_DWORD *)(a2 + 36);
  if ( *(_BYTE *)(a2 + 3) == 0 )
  {
    v3 = *(_BYTE *)(v2 + 76);
    if ( v3 != 64 )
    {
      v4 = *(_BYTE *)(a2 + 4) - 36;
      if ( v4 <= 0x3Du )
      {
        v5 = *(_BYTE *)((char)v4 + v2 + 112);
        if ( v5 != 0 )
          a1 += (51527 * v5 * (v3 - 64)) >> 16;
      }
    }
  }
  v8 = *(_WORD *)(v2 + 280) + a1;
  v6 = sub_34365(v2);
  return sub_345DA(v6 + v8, *(_BYTE *)(a2 + 143));
}

