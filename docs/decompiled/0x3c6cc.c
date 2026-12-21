// sub_3C6CC @ 0x3c6cc size 0x1e0
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __fastcall sub_3C6CC(int a1, int a2, int a3, int a4)
{
  int v5; // ebx
  char v7; // al
  char v8; // al
  char result; // al
  unsigned int v10; // ebx
  int v11; // edx
  int v12; // ecx
  char v13; // al
  unsigned __int8 v14; // bl
  unsigned int v15; // eax
  char v16; // al
  char v17; // al
  char v18; // al
  int v19; // [esp+Ch] [ebp-4h]
  unsigned __int8 v20; // [esp+18h] [ebp+8h]
  unsigned int v21; // [esp+1Ch] [ebp+Ch]

  v5 = *(_DWORD *)(a3 + 36);
  v19 = v5;
  if ( *(_BYTE *)(a4 + 74) != 0 )
  {
    v21 = (unsigned __int16)sub_3C339(0x7Fu, *(_BYTE *)(a4 + 73), *(_BYTE *)(a4 + 70));
    if ( v21 <= 0xD0B )
    {
      v13 = sub_3154A(*(_DWORD *)(v5 + 232), *(_BYTE *)(a3 + 126), *(_BYTE *)(a4 + 71));
      v14 = *(_BYTE *)(a4 + 74);
      v20 = v13;
      v15 = v21 + (unsigned __int16)sub_3C339(*(_BYTE *)(a4 + 73), v14, v13);
      if ( v15 >= 0xFFFF )
        v15 = 0xFFFF;
      if ( v15 <= 0xD0B )
      {
        v17 = sub_3C366((unsigned __int8)(127 - v14), a3);
        byte_F45C9 = 0;
        byte_F45C0 = v17;
        *(_BYTE *)(a3 + 112) = 0;
        goto LABEL_15;
      }
      LOBYTE(v10) = (((3339 - v21) * (unsigned __int16)word_51250[v20]) >> 16) - *(_BYTE *)(a4 + 73) + 127;
      v16 = sub_3C366((unsigned __int8)v10, a3);
      byte_F45C9 = 0;
      byte_F45C0 = v16;
    }
    else
    {
      v10 = (3339 * (unsigned int)(unsigned __int16)word_51250[*(unsigned __int8 *)(a4 + 70)]) >> 16;
      byte_F45C0 = sub_3C366((unsigned __int8)v10, a3);
      byte_F45C9 = sub_3C37F(v10, *(_BYTE *)(a4 + 73));
    }
    *(_BYTE *)(a3 + 112) = sub_3C37F(v10, *(_BYTE *)(a4 + 74));
LABEL_15:
    byte_F45C7 = sub_3C1E1(v12, v11, v19, 0x1Du);
    byte_F45CA = sub_3C239(*(_BYTE *)(a4 + 70), a3);
    v18 = sub_3154A(*(_DWORD *)(*(_DWORD *)(a3 + 36) + 232), *(_BYTE *)(a3 + 126), *(_BYTE *)(a4 + 71));
    result = sub_3C272(a3, v18);
    *(_BYTE *)(a3 + 105) = result;
    goto LABEL_16;
  }
  if ( *(_BYTE *)(a4 + 73) != 0 )
  {
    byte_F45C9 = 0;
    *(_BYTE *)(a3 + 112) = 126;
    byte_F45C7 = sub_3C1E1(a1, a2, v5, 0x1Du);
    v7 = 63;
  }
  else
  {
    byte_F45C9 = 126;
    *(_BYTE *)(a3 + 112) = 126;
    byte_F45C7 = sub_3C1E1(a1, a2, v5, 0x1Du);
    v7 = *(_BYTE *)(a4 + 70);
  }
  byte_F45CA = sub_3C239(v7, a3);
  v8 = sub_3154A(*(_DWORD *)(*(_DWORD *)(a3 + 36) + 232), *(_BYTE *)(a3 + 126), *(_BYTE *)(a4 + 71));
  result = sub_3C272(a3, v8);
  *(_BYTE *)(a3 + 105) = result;
  if ( (unsigned __int8)result > 0x30u )
    result = 48;
LABEL_16:
  *(_BYTE *)(a3 + 111) = result;
  return result;
}

