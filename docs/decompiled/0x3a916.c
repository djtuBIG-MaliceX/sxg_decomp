// sub_3A916 @ 0x3a916 size 0x202
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3A916(int a1, int a2)
{
  char v4; // al
  int v5; // eax
  unsigned __int16 v6; // ax
  bool v7; // zf
  unsigned __int8 *v8; // eax
  int v9; // edi
  int v10; // eax
  char v11; // cl
  int v12; // eax
  __int16 v13; // ax
  int v14; // edi
  char v15; // al
  int v16; // eax
  unsigned __int8 *v18; // [esp-8h] [ebp-30h]
  _BYTE *v19[4]; // [esp+Ch] [ebp-1Ch] BYREF
  int v20; // [esp+1Ch] [ebp-Ch]
  _BYTE *v21; // [esp+20h] [ebp-8h]
  int v22; // [esp+24h] [ebp-4h]
  __int16 v23; // [esp+30h] [ebp+8h]
  int i; // [esp+30h] [ebp+8h]
  int v25; // [esp+34h] [ebp+Ch]

  *(_BYTE *)(a2 + 10) = 0;
  if ( *(_BYTE *)(a1 + 12) == 64 && *(_BYTE *)(a1 + 13) == 64 )
    v4 = *(_BYTE *)(a2 + 2);
  else
    v4 = sub_3CA24(a1, *(_BYTE *)(a2 + 2));
  *(_BYTE *)(a2 + 3) = v4;
  LOWORD(v5) = sub_39EDF(a1, a2);
  v22 = v5;
  if ( (_WORD)v5 == 2 )
  {
    HIBYTE(v6) = *(_BYTE *)(a1 + 1);
    LOBYTE(v6) = *(_BYTE *)(a1 + 2);
    v7 = sub_31B1C(*(unsigned __int8 *)(a1 + 3) | (v6 << 8)) == 0;
    v8 = *(unsigned __int8 **)(a2 + 32);
    if ( v7 )
    {
      v9 = dword_F34C0 + *(unsigned __int16 *)(dword_F34A4 + 2 * v8[17]);
      *(_DWORD *)(a1 + 232) = v9;
    }
    else
    {
      v9 = v8[22] + ((v8[21] + ((v8[20] + (v8[19] << 8)) << 8)) << 8);
      *(_DWORD *)(a1 + 232) = v9;
      if ( byte_CF1E0 == 0 )
        *(_DWORD *)(a2 + 28) = *(_DWORD *)(a2 + 32);
    }
    v10 = sub_3AFDB(v9);
    v11 = **(_BYTE **)(a2 + 28);
    v25 = 0;
    v23 = 0;
    v20 = v10;
    for ( *(_BYTE *)(a2 + 1) = v11; v23 < (__int16)v20; ++v23 )
    {
      v21 = (_BYTE *)sub_3AFF8(v9, v23);
      if ( (unsigned __int16)sub_3B01D(v21, a2) != 0 )
      {
        v12 = (__int16)v25++;
        v19[v12 + 2] = v21;
      }
    }
  }
  else
  {
    LOBYTE(v13) = 1;
    if ( (_WORD)v22 != 1 )
      return v13;
    v25 = 1;
  }
  LOBYTE(v13) = sub_3A7D1(a1, a2);
  if ( *(_BYTE *)(a2 + 25) != 0 )
  {
    v14 = 0;
    if ( (__int16)v25 <= 0 )
    {
      LOBYTE(v13) = *(_BYTE *)(a2 + 24);
      if ( (_BYTE)v13 != 0 )
        LOBYTE(v13) = sub_3A775(a1, *(_BYTE *)(a2 + 24));
    }
    else
    {
      v15 = *(_BYTE *)(a2 + 24);
      if ( v15 != 0 )
      {
        sub_3A775(a1, v15);
      }
      else if ( *(_BYTE *)(a2 + 27) == 0 )
      {
        sub_36B27(a1, (_BYTE *)a2);
      }
      v13 = sub_3C901(a1, v19, v25);
      if ( v13 != 0 )
      {
        if ( (_WORD)v22 == 2 )
        {
          for ( i = (unsigned __int16)v25; i != 0; --i )
          {
            sub_3BE91(v19[v14 + 2], a2);
            sub_3BF26(a1, v19[v14 + 2], a2, 2);
            v16 = sub_3F56F(v19[v14 + 2], *(char *)(a2 + 6), a1);
            v18 = v19[v14 + 2];
            *(_DWORD *)(a2 + 36) = v16;
            sub_3A883((_BYTE *)a1, v19[v14++], v18, (unsigned __int8 *)a2);
          }
        }
        else
        {
          sub_3A883((_BYTE *)a1, v19[0], nullptr, (unsigned __int8 *)a2);
        }
        sub_3C9AE(v19, v25);
        *(_BYTE *)(a1 + 203) = *(_BYTE *)a2;
        LOBYTE(v13) = sub_356C5();
      }
    }
  }
  return v13;
}

