// sub_3131F @ 0x3131f size 0x17f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3131F(int a1, _BYTE *a2, int a3, int a4)
{
  int v4; // eax
  int v6; // edi
  int v7; // ebx
  int v8; // eax
  __int16 v9; // cx
  unsigned __int8 v11; // bl
  unsigned int v12; // eax
  unsigned int v13; // edx
  int v14; // ecx
  bool v15; // al
  __int16 result; // ax
  unsigned int v17; // [esp+Ch] [ebp+Ch]
  unsigned int v18; // [esp+Ch] [ebp+Ch]
  unsigned int v19; // [esp+10h] [ebp+10h]

  v4 = sub_301E8(a1, a4) / -491520;
  if ( (unsigned __int8)v4 > 0x3Fu )
    LOBYTE(v4) = 63;
  *a2 = v4;
  v6 = 12 * (sub_31085(0xAC4400u / *(_DWORD *)(a3 + 20)) - 2048);
  v7 = (sub_301CB(a1, a4) << 8) / 100;
  v8 = v6 + ((unsigned __int16)sub_301AE(a1, a4) << 8) - v7;
  v9 = 100 * v8;
  v8 /= 256;
  a2[3] = 0;
  a2[1] = v8;
  a2[2] = -((unsigned __int16)(v9 - 25600 * v8) >> 8);
  v17 = *(_DWORD *)(a3 + 12);
  v11 = (*(_WORD *)(a3 + 30) == 16) + 1;
  if ( sub_30203(a1, a4) != 0 )
  {
    v19 = sub_3021E(a1, a4);
    v18 = v17 / v11;
    if ( v19 > v18 )
      v19 = v18;
    v12 = sub_30235(a1, a4);
    v13 = v19;
    if ( v12 > v18 - v19 )
      v12 = v18 - v19;
    v14 = v19 * v11;
  }
  else
  {
    v14 = v17;
    v13 = v17 / v11;
    v12 = 0;
  }
  a2[5] = v13;
  a2[3] = BYTE2(v13);
  a2[8] = v12;
  a2[6] = BYTE2(v12);
  a2[9] = BYTE2(v14);
  a2[10] = BYTE1(v14);
  a2[4] = BYTE1(v13);
  a2[7] = BYTE1(v12);
  a2[11] = v14;
  v15 = *(_WORD *)(a3 + 30) == 16;
  a2[13] = 0;
  a2[12] = v15 ? 0 : 0x80;
  a2[14] = sub_2FEC1(a1, a4);
  result = sub_2FEDD(a1, a4);
  a2[15] = result;
  return result;
}

