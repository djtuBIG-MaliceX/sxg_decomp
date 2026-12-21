// sub_361D5 @ 0x361d5 size 0x137
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __fastcall sub_361D5(int a1, int a2, int a3, int a4, int a5)
{
  char *v6; // eax
  int v7; // eax
  int v8; // eax
  int v9; // eax
  __int16 v10; // cx
  __int16 v11; // ax
  __int16 v12; // ax
  __int16 v13; // ax
  __int16 result; // ax
  int v15; // [esp+Ch] [ebp+8h]

  if ( *(_BYTE *)(a3 + 5) == 0 || *(_BYTE *)(a3 + 139) != 0 )
  {
    v15 = *(_DWORD *)(a3 + 36);
    HIWORD(v7) = HIWORD(v15);
    LOWORD(v7) = *(unsigned __int8 *)(a4 + 44);
    v8 = v7 - 64;
    if ( (_WORD)v8 != 0 )
    {
      LOWORD(a1) = *(unsigned __int8 *)(a4 + 45);
      LOWORD(a2) = *(unsigned __int8 *)(a5 + 1);
      a2 = 16 * v8 * (a2 - a1);
      v9 = a2 >> 8;
    }
    else
    {
      LOBYTE(v9) = 0;
    }
    *(_BYTE *)(a3 + 91) = v9;
    *(_BYTE *)(a3 + 92) = sub_35ED7(a4, a2, a1, *(_BYTE *)(a5 + 3));
    sub_35F74(a4, a3, *(_BYTE *)(a5 + 3));
    *(_BYTE *)(a3 + 9) = 0;
    sub_36129(a4, a3, *(_BYTE *)(a4 + 46), *(_BYTE *)(v15 + 26));
    v10 = *(unsigned __int8 *)(a3 + 90);
    if ( *(_WORD *)(a3 + 74) == 0x8000 )
    {
      v11 = 2 * *(unsigned __int8 *)(a4 + 51) - 128;
      v12 = (v11 - ((__int16)(v11 * v10) >> 8)) << 6;
      *(_WORD *)(a3 + 72) = v12;
      *(_WORD *)(a3 + 70) = v12;
    }
    else
    {
      v13 = 2 * *(unsigned __int8 *)(a4 + 50) - 128;
      *(_WORD *)(a3 + 70) = (v13 - ((__int16)(v13 * v10) >> 8)) << 6;
      sub_35FE9(a3, *(_BYTE *)(a4 + 51));
    }
  }
  else
  {
    v6 = (char *)&unk_D3A80 + 148 * *(__int16 *)(a5 + 2 * *(__int16 *)(a5 + 22) + 18);
    *(_BYTE *)(a3 + 91) = v6[94];
    *(_BYTE *)(a3 + 92) = v6[95];
    *(_BYTE *)(a3 + 90) = v6[96];
    *(_BYTE *)(a3 + 9) = v6[93];
    *(_WORD *)(a3 + 72) = *((_WORD *)v6 + 38);
    *(_WORD *)(a3 + 74) = *((_WORD *)v6 + 39);
    *(_WORD *)(a3 + 70) = *((_WORD *)v6 + 35);
  }
  result = *(__int16 *)(a3 + 70) >> 2;
  *(_WORD *)(a3 + 28) = result;
  return result;
}

