// sub_31B78 @ 0x31b78 size 0x2a1
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned int __userpurge sub_31B78@<eax>(unsigned __int16 a1@<bx>, int a2@<esi>, int a3, int a4)
{
  int v4; // edi
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int v11; // eax
  int v12; // eax
  int v13; // edi
  int v14; // eax
  unsigned __int16 v15; // ax
  int v16; // eax
  unsigned __int16 v17; // ax
  int v18; // eax
  unsigned __int16 v19; // ax
  char v20; // al
  int v21; // eax
  int v22; // eax
  int v23; // eax
  int v24; // eax
  unsigned int v25; // eax
  unsigned int result; // eax
  int v27; // [esp+4h] [ebp-8h]
  int v28; // [esp+8h] [ebp-4h]

  v4 = a3;
  *(_DWORD *)(a2 + 108) = sub_30000(a3, a1);
  *(_DWORD *)(a2 + 112) = sub_3007C(a3, a1);
  *(_DWORD *)(a2 + 116) = sub_3001F(a3, a1);
  *(_DWORD *)(a2 + 120) = sub_3009B(a3, a1);
  *(_DWORD *)(a2 + 124) = sub_30000(a3, a1);
  *(_DWORD *)(a2 + 128) = sub_30117(a3, a1);
  *(_DWORD *)(a2 + 132) = sub_300BA(a3, a1);
  *(_DWORD *)(a2 + 136) = sub_30136(a3, a1);
  v5 = (sub_2FFC2(a3, a1) + 61440) / 122880;
  if ( v5 < 0 )
    v5 = -v5;
  *(_BYTE *)(a2 + 88) = v5;
  v6 = sub_2FFE1(a3, a1) / (int)&unk_D8000;
  if ( v6 < 0 )
    v6 = -v6;
  *(_BYTE *)(a2 + 89) = v6;
  v7 = sub_2FF65(a3, a1);
  *(_WORD *)(a2 + 104) = sub_30EDB(5, v7);
  v8 = sub_2FF47(a3, a1);
  *(_BYTE *)(a2 + 9) = sub_30EDB(4, v8);
  v9 = sub_2FFA3(a3, a1) / (int)&unk_D8000;
  if ( v9 < 0 )
    v9 = -v9;
  if ( v9 > 15 )
    LOBYTE(v9) = 15;
  *(_BYTE *)(a2 + 12) = v9;
  v10 = sub_2FF84(a3, a1) / (int)&unk_F0000;
  if ( v10 < 0 )
    v10 = -v10;
  *(_BYTE *)(a2 + 14) = v10;
  v11 = sub_30155(a3, a1) / (int)&_ImageBase;
  v28 = v11;
  if ( v11 != 0 )
  {
    if ( v11 < 0 )
      v28 = -v11;
    v12 = v28 * (sub_300D9(a3, a1) / (int)&unk_A0000) / 100;
    v13 = v28 - v12;
    v27 = v12;
    *(_WORD *)(a2 + 140) = v28;
    *(_WORD *)(a2 + 142) = v28 - v12;
    v14 = sub_30000(a3, a1);
    v15 = sub_30EDB(8, v14);
    *(_BYTE *)(a2 + 24) = sub_30EDB(9, (unsigned __int16)(40 * v28 / (50 * v15)) << 16);
    v16 = sub_300BA(a3, a1);
    v17 = sub_30EDB(8, v16);
    *(_BYTE *)(a2 + 26) = sub_30EDB(9, (unsigned __int16)(40 * v13 / (50 * v17)) << 16);
    v18 = sub_300F8(a3, a1);
    v19 = sub_30EDB(8, v18);
    *(_BYTE *)(a2 + 27) = sub_30EDB(9, (unsigned __int16)(40 * v27 / (50 * v19)) << 16);
    v20 = sub_30155(a3, a1) / 1245184 + 64;
    *(_BYTE *)(a2 + 30) = v20;
    *(_BYTE *)(a2 + 29) = v20;
    v4 = a3;
    *(_BYTE *)(a2 + 31) = (*(unsigned __int8 *)(a2 + 30) - 64) * (sub_300D9(a3, a1) / (int)&unk_A0000) / 100 + 64;
  }
  v21 = sub_30174(v4, a1);
  *(_BYTE *)(a2 + 67) = sub_30EDB(7, v21);
  v22 = sub_30000(v4, a1);
  *(_BYTE *)(a2 + 71) = (unsigned __int8)sub_30EDB(1, v22) >> 1;
  v23 = sub_3001F(v4, a1);
  *(_BYTE *)(a2 + 73) = (unsigned __int8)sub_30EDB(2, v23) >> 1;
  v24 = sub_3005D(v4, a1);
  *(_BYTE *)(a2 + 74) = (unsigned __int8)sub_30EDB(3, v24) >> 1;
  v25 = sub_3003E(v4, a1);
  if ( v25 > 0x3E80000 )
    v25 = 65536000;
  result = (127 * HIWORD(v25) + 500) / 0x3E8u;
  *(_BYTE *)(a2 + 76) = result;
  return result;
}

