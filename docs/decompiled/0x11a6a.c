// sub_11A6A @ 0x11a6a size 0x11d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_11A6A(struct _KMUTANT *this, _DWORD *a2, int a3, int a4, int a5)
{
  __int16 v6; // ax
  _DWORD *v7; // eax
  _DWORD *v8; // edx
  _DWORD *v9; // esi
  int *v10; // eax
  int v11; // ecx
  _DWORD *v12; // eax
  __int16 v13; // di
  unsigned int v14; // ecx
  bool v15; // cc
  _DWORD *v16; // eax

  if ( *(_WORD *)(a5 + 12) != 1 )
    return -2005397206;
  if ( *(_WORD *)(a5 + 14) != 1 )
    return -2005397211;
  v6 = *(_WORD *)(a5 + 26);
  if ( v6 != 8 && v6 != 16 )
    return -2005397205;
  if ( *(_DWORD *)(a5 + 8) >= *(_DWORD *)(a3 + 8) )
    return -2005397205;
  v7 = (_DWORD *)sub_12230(0x28u);
  v8 = nullptr;
  if ( v7 != nullptr )
    v9 = sub_1151A(v7);
  else
    v9 = nullptr;
  if ( v9 == v8 )
    return -2147024882;
  v10 = *(int **)(a4 + 4 * *(_DWORD *)(a5 + 8));
  v9[6] = *(_DWORD *)(a3 + 4);
  v9[9] = a3;
  v9[4] = v8;
  v9[3] = v8;
  v11 = *v10;
  v12 = v10 + 1;
  v9[1] = v11;
  v9[5] = v12;
  v9[2] = *(_DWORD *)(a5 + 16);
  v13 = *(_WORD *)(a5 + 26);
  if ( v13 == 8 )
  {
    v14 = 0;
    v15 = v9[1] <= (unsigned int)v8;
    *((_BYTE *)v9 + 32) = 2;
    if ( !v15 )
    {
      do
        *((_BYTE *)v12 + v14++) += 0x80;
      while ( v14 < v9[1] );
    }
  }
  else if ( v13 == 16 )
  {
    v9[1] >>= 1;
    *((_BYTE *)v9 + 32) = 1;
  }
  ++v9[1];
  sub_12274(this + 8);
  v16 = (_DWORD *)this + v9[6] % 0x1Fu + 31;
  *v9 = *v16;
  *v16 = v9;
  sub_12288(this + 8);
  *a2 = v9;
  ++*((_WORD *)v9 + 14);
  return 0;
}

