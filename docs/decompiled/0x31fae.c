// sub_31FAE @ 0x31fae size 0x23a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_31FAE(int a1)
{
  _DWORD *v1; // eax
  _DWORD *v2; // esi
  int v3; // edi
  unsigned __int16 v4; // ax
  unsigned __int16 v5; // ax
  _BYTE *v6; // eax
  _BYTE *v7; // esi
  char v8; // al
  int v9; // eax
  _DWORD *v10; // eax
  unsigned __int16 v11; // ax
  _DWORD *v12; // eax
  int v14; // [esp-4h] [ebp-2Ch]
  int v15; // [esp-4h] [ebp-2Ch]
  _DWORD *v16; // [esp+Ch] [ebp-1Ch]
  int v17; // [esp+10h] [ebp-18h]
  int v18; // [esp+14h] [ebp-14h]
  unsigned int v19; // [esp+18h] [ebp-10h] BYREF
  _DWORD *v20; // [esp+1Ch] [ebp-Ch]
  int v21; // [esp+20h] [ebp-8h]
  unsigned int v22; // [esp+24h] [ebp-4h]

  v1 = sub_27EF4((void *)0x314);
  ++dword_E8B20;
  v2 = v1;
  v1[195] = 0;
  v1[196] = dword_E8A10;
  v16 = v1;
  if ( dword_E8A10 != 0 )
    *(_DWORD *)(dword_E8A10 + 780) = v1;
  v3 = a1;
  dword_E8A10 = (int)v1;
  v1[192] = sub_2FBAB(a1);
  v2[193] = sub_2FC38(a1) & 0xFFFFFF;
  *((_WORD *)v2 + 388) = sub_31EF5();
  v22 = 0;
  v20 = v2 + 64;
  while ( 1 )
  {
    sub_2FC46(v3, &v19);
    v21 = 0;
    if ( v19 != 0 )
    {
      while ( 1 )
      {
        v4 = sub_2FEC1(v3, v21);
        if ( v4 <= v22 )
        {
          v5 = sub_2FEDD(v3, v21);
          if ( v22 <= v5 )
            break;
        }
        if ( ++v21 >= v19 )
          goto LABEL_8;
      }
    }
    else
    {
LABEL_8:
      v21 = -1;
    }
    if ( v21 != -1 )
      break;
    *((_WORD *)v2 + v22) = -1;
    *v20 = 0;
LABEL_14:
    ++v22;
    ++v20;
    if ( v22 >= 0x80 )
      return (int)v2;
  }
  *((_WORD *)v2 + v22) = v22 + 24576;
  v6 = sub_27EF4((void *)0x1E);
  ++dword_E8B20;
  v7 = v6;
  if ( v6 != nullptr )
  {
    v14 = v21;
    *v20 = v6;
    *v6 = 64;
    v6[1] = 64;
    v6[2] = 127;
    v8 = sub_2FEFA(v3, v14);
    v15 = v21;
    v7[3] = v8;
    v7[4] = 64;
    v7[5] = 127;
    v7[6] = 127;
    v7[7] = 127;
    v7[8] = 0;
    v7[9] = 1;
    v7[10] = 1;
    v7[11] = 0;
    v7[12] = 0;
    v7[13] = 0;
    v7[14] = 0;
    v7[15] = 0;
    v9 = sub_30193(v3, v15);
    v10 = sub_30BA6(v9);
    v17 = 12 * (sub_31085(0xAC4400u / v10[5]) - 2048);
    v18 = (sub_301CB(v3, v21) << 8) / 100;
    v11 = sub_301AE(v3, v21);
    v3 = a1;
    v12 = sub_31F17(
            a1,
            v21,
            (v17 + (v11 << 8) - v18) / 256 - v22 + 64,
            -((unsigned __int16)(100 * (v17 + (v11 << 8) - v18) - 25600 * ((v17 + (v11 << 8) - v18) / 256)) >> 8));
    v7[19] = HIBYTE(v12);
    v7[20] = BYTE2(v12);
    v7[18] = 0;
    v7[21] = BYTE1(v12);
    v7[22] = (_BYTE)v12;
    v7[23] = 0;
    v7[24] = 0;
    v7[25] = 0;
    v7[26] = 0;
    v7[27] = 0;
    v7[28] = 0;
    v7[29] = 0;
    v7[16] = 0;
    v7[17] = 0;
    v2 = v16;
    goto LABEL_14;
  }
  return -2147467259;
}

