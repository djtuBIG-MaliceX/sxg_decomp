// sub_39340 @ 0x39340 size 0xca
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __usercall sub_39340@<ax>(unsigned __int8 a1@<al>, int a2@<edx>)
{
  int v2; // eax
  int i; // esi
  __int16 v4; // di
  int *v5; // eax
  int v6; // ecx
  __int16 v7; // bx
  int v8; // esi
  __int16 v9; // ax
  __int16 v11; // [esp+Ch] [ebp-Ch]
  __int16 v12; // [esp+10h] [ebp-8h]
  unsigned __int8 v13; // [esp+17h] [ebp-1h]

  v2 = 72 * a1;
  v13 = 0xFFu;
  for ( i = dword_CF340[v2]; i != 0; i = *(_DWORD *)(i + 40) )
  {
    if ( *(_BYTE *)(i + 7) != 0 && v13 > *(_BYTE *)(i + 126) )
      v13 = *(_BYTE *)(i + 126);
  }
  v4 = -1;
  v5 = &dword_CF340[v2];
  v11 = 256;
  v12 = 256;
  v6 = *v5;
  v7 = -1;
  while ( v6 != 0 )
  {
    *(_BYTE *)(v6 + 142) = 0;
    v6 = *(_DWORD *)(v6 + 40);
  }
  v8 = *v5;
  if ( *v5 != 0 )
  {
    do
    {
      if ( *(_BYTE *)(v8 + 142) == 0 && *(_BYTE *)(v8 + 7) != 0 )
      {
        v9 = sub_39230(v6, a2, (char *)v8);
        if ( v9 < v12 )
        {
          v4 = *(_WORD *)v8;
          v12 = v9;
        }
        LOBYTE(v6) = v13;
        if ( v13 != *(_BYTE *)(v8 + 126) && v9 < v11 )
        {
          v7 = *(_WORD *)v8;
          v11 = v9;
        }
      }
      v8 = *(_DWORD *)(v8 + 40);
    }
    while ( v8 != 0 );
    if ( v4 != -1 && byte_D3AFE[148 * v4] == v13 && v7 != -1 )
      return v7;
  }
  return v4;
}

