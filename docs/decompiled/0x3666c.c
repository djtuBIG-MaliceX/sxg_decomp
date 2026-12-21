// sub_3666C @ 0x3666c size 0x1b9
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __userpurge sub_3666C@<ax>(int a1@<eax>, int a2@<edx>, int a3@<ecx>, int a4, unsigned __int8 *a5, int a6)
{
  char *v6; // eax
  int v7; // ebx
  int v8; // eax
  int v9; // eax
  int v10; // edx
  int v11; // edx
  int v12; // ecx
  char v13; // al
  int v14; // eax
  unsigned __int8 v15; // al
  char v16; // al
  unsigned __int8 v17; // al
  int v18; // eax
  int v19; // eax
  __int16 v20; // ax
  int v21; // eax
  int v22; // edx
  int v23; // eax
  int v24; // eax
  __int16 result; // ax
  unsigned __int8 v26; // [esp+14h] [ebp+10h]

  if ( *(_BYTE *)(a4 + 5) == 0 || *(_BYTE *)(a4 + 139) != 0 )
  {
    v7 = *(_DWORD *)(a4 + 36);
    LOWORD(a1) = a5[20];
    v8 = a1 - 64;
    if ( (_WORD)v8 != 0 )
    {
      HIWORD(v10) = HIWORD(a6);
      LOWORD(v10) = *(unsigned __int8 *)(a6 + 1);
      LOWORD(a3) = a5[21];
      a2 = 16 * v8 * (v10 - a3);
      v9 = a2 >> 8;
    }
    else
    {
      LOBYTE(v9) = 0;
    }
    *(_BYTE *)(a4 + 83) = v9;
    *(_BYTE *)(a4 + 84) = sub_363D5((int)a5, a2, a3, *(_BYTE *)(a6 + 3));
    v13 = sub_36452((int)a5, v11, v12, *(_BYTE *)(a6 + 3));
    *(_BYTE *)(a4 + 6) = 0;
    *(_BYTE *)(a4 + 85) = v13;
    v14 = *(_DWORD *)(v7 + 232);
    if ( *(_BYTE *)(v14 + 2) == 0xFF )
      v15 = sub_3158F(v14, *(_BYTE *)(a4 + 127));
    else
      v15 = a5[22];
    v26 = v15;
    v16 = *(_BYTE *)(v7 + 99) - 64;
    if ( v16 > 0 )
    {
      v17 = byte_511A0[v16];
      if ( v17 < v26 )
        v26 = v17;
    }
    else
    {
      v26 -= v16 >> 1;
      if ( v26 > 0x3Fu )
        v26 = 63;
    }
    LOWORD(v18) = sub_36411((_BYTE *)a4, v26, *(_BYTE *)(v7 + 26));
    *(_WORD *)(a4 + 64) = v18;
    if ( (_WORD)v18 == 0x8000 )
    {
      LOWORD(v18) = a5[27];
      v19 = v18 - 64;
      if ( (_WORD)v19 != 0 )
        v20 = sub_3630C(*(unsigned __int8 *)(a4 + 85), (int)a5, *(_BYTE *)(a4 + 85), v19);
      else
        v20 = 0;
      *(_WORD *)(a4 + 62) = v20;
      *(_WORD *)(a4 + 60) = v20;
    }
    else
    {
      LOWORD(v18) = a5[26];
      v21 = v18 - 64;
      if ( (_WORD)v21 != 0 )
        v22 = sub_3630C(*(unsigned __int8 *)(a4 + 85), (int)a5, *(_BYTE *)(a4 + 85), v21);
      else
        v22 = 0;
      *(_WORD *)(a4 + 60) = v22;
      if ( *(_BYTE *)(v7 + 98) == 64 )
        v23 = 0;
      else
        v23 = (__int16)sub_36393(*(unsigned __int8 *)(v7 + 98) - 64, *(_BYTE *)(a4 + 85));
      v24 = v22 + v23;
      *(_WORD *)(a4 + 60) = v24;
      LOBYTE(v24) = a5[27];
      sub_3648F(v24, (int)a5, a4);
    }
  }
  else
  {
    v6 = (char *)&unk_D3A80 + 148 * *(__int16 *)(a6 + 2 * *(__int16 *)(a6 + 22) + 18);
    *(_BYTE *)(a4 + 83) = v6[87];
    *(_BYTE *)(a4 + 84) = v6[88];
    *(_BYTE *)(a4 + 85) = v6[89];
    *(_BYTE *)(a4 + 6) = v6[86];
    *(_WORD *)(a4 + 62) = *((_WORD *)v6 + 33);
    *(_WORD *)(a4 + 64) = *((_WORD *)v6 + 34);
    *(_WORD *)(a4 + 60) = *((_WORD *)v6 + 30);
  }
  result = *(__int16 *)(a4 + 60) >> 2;
  *(_WORD *)(a4 + 58) = result;
  return result;
}

