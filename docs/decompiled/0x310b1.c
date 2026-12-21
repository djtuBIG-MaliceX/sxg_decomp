// sub_310B1 @ 0x310b1 size 0x26e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned int __userpurge sub_310B1@<eax>(int a1@<edi>, int a2@<esi>, int a3)
{
  int v3; // eax
  int v4; // eax
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int v9; // eax
  int v10; // ebp
  int v11; // eax
  int v12; // eax
  int v13; // ebx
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
  int v27; // [esp+0h] [ebp-4h]

  *(_DWORD *)(a2 + 108) = sub_2FD56(a1);
  *(_DWORD *)(a2 + 112) = sub_2FDB2(a1);
  *(_DWORD *)(a2 + 116) = sub_2FD6D(a1);
  *(_DWORD *)(a2 + 120) = sub_2FDC9(a1);
  *(_DWORD *)(a2 + 124) = sub_2FDE0(a1);
  *(_DWORD *)(a2 + 128) = sub_2FE3C(a1);
  *(_DWORD *)(a2 + 132) = sub_2FDF7(a1);
  *(_DWORD *)(a2 + 136) = sub_2FE53(a1);
  v3 = (sub_2FD28(a1) + 61440) / 122880;
  if ( v3 < 0 )
    v3 = -v3;
  *(_BYTE *)(a2 + 88) = v3;
  v4 = 2 * sub_2FD3F(a1) / (int)&_ImageBase / 27;
  if ( v4 < 0 )
    v4 = -v4;
  *(_BYTE *)(a2 + 89) = v4;
  v5 = sub_2FCE3(a1);
  *(_WORD *)(a2 + 104) = sub_30EDB(5, v5);
  v6 = sub_2FCCD(a1);
  *(_BYTE *)(a2 + 9) = sub_30EDB(4, v6);
  v7 = sub_2FD11(a1) / (int)&unk_D8000;
  if ( v7 < 0 )
    v7 = -v7;
  if ( v7 > 15 )
    LOBYTE(v7) = 15;
  *(_BYTE *)(a2 + 12) = v7;
  v8 = sub_2FCFA(a1) / (int)&unk_F0000;
  if ( v8 < 0 )
    v8 = -v8;
  *(_BYTE *)(a2 + 14) = v8;
  v9 = sub_2FE6A(a1) / (int)&_ImageBase;
  v10 = v9;
  if ( v9 != 0 )
  {
    if ( v9 < 0 )
      v10 = -v9;
    v11 = sub_2FE0E(a1);
    *(_WORD *)(a2 + 140) = v10;
    v12 = v10 * (v11 / (int)&unk_A0000) / 100;
    v13 = v10 - v12;
    v27 = v12;
    *(_WORD *)(a2 + 142) = v10 - v12;
    v14 = sub_2FDE0(a1);
    v15 = sub_30EDB(8, v14);
    *(_BYTE *)(a2 + 24) = sub_30EDB(9, (unsigned __int16)(40 * v10 / (50 * v15)) << 16);
    v16 = sub_2FDF7(a1);
    v17 = sub_30EDB(8, v16);
    *(_BYTE *)(a2 + 26) = sub_30EDB(9, (unsigned __int16)(40 * v13 / (50 * v17)) << 16);
    v18 = sub_2FE25(a1);
    v19 = sub_30EDB(8, v18);
    *(_BYTE *)(a2 + 27) = sub_30EDB(9, (unsigned __int16)(40 * v27 / (50 * v19)) << 16);
    v20 = sub_2FE6A(a1) / 1245184 + 64;
    *(_BYTE *)(a2 + 30) = v20;
    *(_BYTE *)(a2 + 29) = v20;
    *(_BYTE *)(a2 + 31) = (*(unsigned __int8 *)(a2 + 30) - 64) * (sub_2FE0E(a1) / (int)&unk_A0000) / 100 + 64;
  }
  v21 = sub_2FE81(a1);
  *(_BYTE *)(a2 + 67) = sub_30EDB(7, v21);
  v22 = sub_2FD56(a1);
  *(_BYTE *)(a2 + 71) = (unsigned __int8)sub_30EDB(1, v22) >> 1;
  v23 = sub_2FD6D(a1);
  *(_BYTE *)(a2 + 73) = (unsigned __int8)sub_30EDB(2, v23) >> 1;
  v24 = sub_2FD9B(a1);
  *(_BYTE *)(a2 + 74) = (unsigned __int8)sub_30EDB(3, v24) >> 1;
  v25 = sub_2FD84(a1);
  if ( v25 > 0x3E80000 )
    v25 = 65536000;
  result = (127 * HIWORD(v25) + 500) / 0x3E8u;
  *(_BYTE *)(a2 + 76) = result;
  return result;
}

