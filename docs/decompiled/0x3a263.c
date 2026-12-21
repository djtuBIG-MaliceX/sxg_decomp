// sub_3A263 @ 0x3a263 size 0x220
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __userpurge sub_3A263@<al>(__int16 *a1@<eax>, unsigned __int8 *a2)
{
  unsigned __int8 *v2; // esi
  __int16 *v3; // ebx
  unsigned __int8 v4; // dl
  unsigned __int8 *v5; // edi
  int v6; // eax
  unsigned __int8 v7; // al
  char v8; // al
  __int16 *v9; // ecx
  bool v10; // zf
  __int16 v11; // dx
  unsigned __int8 *v12; // edi
  unsigned __int8 *v13; // edi
  _BYTE *v14; // esi
  _WORD *v15; // ecx
  __int16 v16; // ax
  unsigned __int8 v17; // al
  bool v18; // cc
  char *v19; // edi
  char v20; // cf
  int v21; // ecx
  char *v22; // edi
  int i; // ecx
  unsigned __int8 *v25; // [esp-8h] [ebp-34h]
  _DWORD v26[2]; // [esp+8h] [ebp-24h] BYREF
  _DWORD v27[3]; // [esp+10h] [ebp-1Ch] BYREF
  _WORD *v28; // [esp+1Ch] [ebp-10h]
  int v29; // [esp+20h] [ebp-Ch]
  __int16 *v30; // [esp+24h] [ebp-8h]
  int v31; // [esp+28h] [ebp-4h]

  v2 = a2;
  v3 = a1;
  LOBYTE(a1) = *a2;
  if ( *((_BYTE *)v3 + 203) == *a2 )
  {
    v4 = 0;
    if ( *((_BYTE *)v3 + 213) != 0 )
    {
      v5 = (unsigned __int8 *)v3 + 205;
      v6 = *((unsigned __int8 *)v3 + 213);
      do
      {
        if ( *v5 >= v4 )
          v4 = *v5;
        ++v5;
        --v6;
      }
      while ( v6 != 0 );
    }
    a2[9] = v4;
    if ( *((_BYTE *)v3 + 96) != 0 )
    {
      a2[13] = *((_BYTE *)v3 + 200) != *((_BYTE *)v3 + 3);
      a2[11] = sub_3A15A(*a2, (int)a2, (int)v3);
      a2[12] = a2[9];
      a2[10] = sub_36CB1(a2);
    }
    else
    {
      a2[10] = 0;
    }
    v7 = a2[9];
    a2[1] = v7;
    *a2 = v7;
    v8 = *((_BYTE *)v3 + 219);
    a2[2] = v8;
    if ( *((_BYTE *)v3 + 12) != 64 || *((_BYTE *)v3 + 13) != 64 )
      v8 = sub_3CA24(v3, v8);
    a2[3] = v8;
    a1 = (__int16 *)sub_3B06F(v3, v26, a2);
    v30 = a1;
    if ( (_WORD)a1 != 0 )
    {
      v31 = 0;
      v29 = 255;
      a1 = (__int16 *)(a2 + 18);
      v9 = v3 + 107;
      do
      {
        v10 = (_WORD)v29 == 255;
        v11 = *v9;
        *a1 = *v9;
        if ( v10 && v11 != -1 && byte_D3A88[148 * v11] != 0 )
          v29 = v31;
        ++v31;
        ++v9;
        ++a1;
      }
      while ( (__int16)v31 < 2 );
      if ( *((_BYTE *)v3 + 96) == 0 || (_WORD)v29 != 255 )
      {
        if ( (_WORD)v29 != 255 )
          sub_3A133((int)a2, v29);
        sub_39FC9(v3);
        LOWORD(a1) = sub_3C901(v3, v27, v30);
        if ( (_WORD)a1 != 0 )
        {
          v31 = 0;
          if ( (__int16)v30 > 0 )
          {
            v28 = v3 + 107;
            v29 = 0;
            do
            {
              v12 = *(unsigned __int8 **)((char *)v26 + v29);
              sub_3BE91(v12, v2);
              sub_3BF26(v3, v12, v2, 0);
              *((_DWORD *)v2 + 9) = sub_3F56F(v12, (char)v2[6], v3);
              *((_WORD *)v2 + 11) = v31;
              v25 = v12;
              v13 = v2;
              v14 = *(_BYTE **)((char *)v27 + v29);
              v27[2] = v14;
              sub_3A21D((int)v3, v13, v14, v25);
              v15 = v28;
              ++v31;
              ++v28;
              v29 += 4;
              v16 = *(_WORD *)v14;
              v2 = a2;
              *v15 = v16;
            }
            while ( (__int16)v31 < (__int16)v30 );
          }
          sub_3C9AE(v27, (__int16)v30);
          v17 = *v2;
          *((_BYTE *)v3 + 204) = 0;
          v18 = (__int16)v30 < 2;
          *((_BYTE *)v3 + 203) = v17;
          *((_BYTE *)v3 + 200) = *((_BYTE *)v3 + 3);
          *((_BYTE *)v3 + 219) = v2[2];
          if ( v18 )
          {
            v19 = (char *)&v3[(__int16)v30 + 107];
            v20 = (2 - (_BYTE)v30) & 1;
            v21 = (unsigned __int16)(2 - (_WORD)v30) >> 1;
            memset(v19, 0xFFu, 4 * v21);
            v22 = &v19[4 * v21];
            for ( i = v20; i != 0; --i )
            {
              *(_WORD *)v22 = -1;
              v22 += 2;
            }
          }
          LOBYTE(a1) = sub_356C5();
        }
      }
    }
  }
  return (char)a1;
}

