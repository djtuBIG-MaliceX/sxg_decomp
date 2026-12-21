// sub_3A4F8 @ 0x3a4f8 size 0x23e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3A4F8(int a1, _BYTE *a2)
{
  _BYTE *v3; // esi
  char v4; // al
  int result; // eax
  int v6; // edx
  _WORD *v7; // eax
  _WORD *v8; // ecx
  __int16 *v9; // edi
  char *v10; // eax
  int v11; // ecx
  char v12; // cl
  unsigned __int8 v13; // dl
  unsigned __int8 *v14; // edi
  unsigned __int8 v15; // al
  unsigned __int8 *v16; // edi
  _BYTE *v17; // edi
  _BYTE *v18; // esi
  _WORD *v19; // ecx
  __int16 v20; // ax
  __int16 v21; // di
  char v22; // al
  char *v23; // ebx
  char v24; // cf
  int v25; // ecx
  char *v26; // edi
  int j; // ecx
  unsigned __int8 *v28; // [esp-8h] [ebp-30h]
  _DWORD v29[2]; // [esp+8h] [ebp-20h] BYREF
  _DWORD v30[3]; // [esp+10h] [ebp-18h] BYREF
  _WORD *v31; // [esp+1Ch] [ebp-Ch]
  int v32; // [esp+20h] [ebp-8h]
  int v33; // [esp+24h] [ebp-4h]
  int i; // [esp+30h] [ebp+8h]
  _WORD *v35; // [esp+30h] [ebp+8h]
  int v36; // [esp+30h] [ebp+8h]

  v3 = a2;
  sub_3A1EF((_BYTE *)a1, (int)a2);
  sub_3A483((_BYTE *)a1, a2);
  if ( *(_BYTE *)(a1 + 12) == 64 && *(_BYTE *)(a1 + 13) == 64 )
    v4 = a2[2];
  else
    v4 = sub_3CA24(a1, a2[2]);
  a2[3] = v4;
  result = sub_3B06F(a1, v29, a2);
  v32 = result;
  if ( (_WORD)result != 0 )
  {
    v6 = 2;
    v7 = a2 + 18;
    v8 = (_WORD *)(a1 + 214);
    do
    {
      *v7++ = *v8++;
      --v6;
    }
    while ( v6 != 0 );
    sub_3A133((int)a2, 0);
    sub_39FC9((_BYTE *)a1);
    if ( *(_BYTE *)(a1 + 213) == 0 )
    {
      v9 = (__int16 *)(a2 + 18);
      for ( i = 2; i != 0; --i )
      {
        if ( *v9 != -1 )
        {
          v10 = (char *)&unk_D3A80 + 148 * *v9;
          if ( v10[125] == *(_BYTE *)(a1 + 221) && v10[132] == 0 && v10[8] == 0 && v10[7] != 0 )
            sub_37C4D((int)&unk_D3A80 + 148 * *v9);
        }
        ++v9;
      }
      *(_DWORD *)(a1 + 214) = -1;
      *(_BYTE *)(a1 + 213) = 0;
    }
    result = sub_3C901(a1, v30, v32);
    if ( (_WORD)result != 0 )
    {
      sub_3A030(v11, a1, *a2);
      v12 = *a2;
      if ( *(unsigned __int8 *)(a1 + 213) >= 8u )
      {
        v35 = nullptr;
        v13 = 0x80;
        v14 = (unsigned __int8 *)(a1 + 205);
        do
        {
          v15 = *v14;
          if ( *v14 < v13 )
          {
            v31 = v35;
            v13 = v15;
          }
          v35 = (_WORD *)((char *)v35 + 1);
          ++v14;
        }
        while ( (unsigned __int16)v35 < 8u );
        *(_BYTE *)((unsigned __int16)v31 + a1 + 205) = v12;
      }
      else
      {
        *(_BYTE *)((unsigned __int8)(*(_BYTE *)(a1 + 213))++ + a1 + 205) = v12;
      }
      v33 = 0;
      if ( (__int16)v32 > 0 )
      {
        v31 = (_WORD *)(a1 + 214);
        v36 = 0;
        do
        {
          v16 = (unsigned __int8 *)v29[v36];
          sub_3BE91(v16, v3);
          sub_3BF26(a1, v16, v3, 0);
          *((_DWORD *)v3 + 9) = sub_3F56F(v16, (char)v3[6], a1);
          *((_WORD *)v3 + 11) = v33;
          v28 = v16;
          v17 = v3;
          v18 = (_BYTE *)v30[v36];
          v30[2] = v18;
          sub_3A21D(a1, v17, v18, v28);
          v19 = v31;
          ++v33;
          ++v31;
          ++v36;
          v20 = *(_WORD *)v18;
          v3 = a2;
          *v19 = v20;
        }
        while ( (__int16)v33 < (__int16)v32 );
      }
      v21 = v32;
      sub_3C9AE(v30, v32);
      v22 = *v3;
      *(_BYTE *)(a1 + 204) = 0;
      *(_BYTE *)(a1 + 203) = v22;
      *(_BYTE *)(a1 + 200) = *(_BYTE *)(a1 + 3);
      *(_BYTE *)(a1 + 219) = v3[2];
      if ( v21 < 2 )
      {
        v23 = (char *)(a1 + 2 * v21 + 214);
        v24 = (2 - v21) & 1;
        v25 = (unsigned __int16)(2 - v21) >> 1;
        memset(v23, 0xFFu, 4 * v25);
        v26 = &v23[4 * v25];
        for ( j = v24; j != 0; --j )
        {
          *(_WORD *)v26 = -1;
          v26 += 2;
        }
      }
      return sub_356C5();
    }
  }
  return result;
}

