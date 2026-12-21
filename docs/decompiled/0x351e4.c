// sub_351E4 @ 0x351e4 size 0xf9
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_351E4@<eax>(int a1@<edx>, int a2@<ecx>, int a3@<edi>, int a4@<esi>, int a5)
{
  int v5; // eax
  _BYTE *v6; // ebx
  int v7; // ecx
  int v8; // eax
  int v9; // ecx
  int v10; // eax
  __int16 v11; // ax
  int v12; // eax
  __int16 v13; // bx
  int result; // eax
  int v15; // [esp+4h] [ebp-4h]

  *(_BYTE *)(a3 + 4) = *(_BYTE *)(a4 + 1);
  v5 = *(_DWORD *)(a4 + 36);
  LOWORD(a1) = *(unsigned __int8 *)(v5 + 1);
  LOWORD(a2) = *(char *)(a4 + 6);
  LOWORD(v5) = *(char *)(v5 + 2);
  v6 = *(_BYTE **)(a3 + 36);
  v7 = v5 + 100 * (a2 - a1);
  if ( *(_BYTE *)(a3 + 3) != 0 )
  {
    v8 = *(_DWORD *)(a3 + 48);
    LOWORD(v8) = *(unsigned __int8 *)(v8 + 1);
  }
  else
  {
    HIWORD(v8) = (unsigned int)(*(unsigned __int8 *)(a4 + 1) / 12) >> 16;
    a1 = *(unsigned __int8 *)(a4 + 1) % 12;
    v6 = *(_BYTE **)(a3 + 36);
    LOWORD(v8) = word_E8A08 + (unsigned __int8)v6[a1 + 58];
  }
  LOWORD(a1) = *(char *)(a4 + 7);
  v9 = v7 + v8 - 64;
  HIWORD(v10) = HIWORD(a5);
  LOWORD(v10) = *(unsigned __int8 *)(a5 + 14);
  v15 = v9 + v10 + a1 - 64;
  v11 = 16 * ((char)v6[10] + 16 * ((char)v6[9] - 8));
  if ( v11 != 0 )
  {
    if ( byte_CF1E0 != 0 )
      v12 = sub_3BB98(v11);
    else
      v12 = sub_3BBB9(v11, *(_BYTE *)(a4 + 1));
    v15 += v12;
  }
  *(_WORD *)(a3 + 18) = v15;
  if ( v6[7] == 0 )
    LOWORD(v15) = word_F511C + v15;
  sub_36971(a3, a5, a4);
  v13 = *(_WORD *)(a3 + 24) + v15;
  sub_3666C(a3, a5, a4);
  LOWORD(v15) = *(_WORD *)(a3 + 58) + v13;
  result = sub_3465C(v15, a3);
  word_F45C4 = result;
  return result;
}

