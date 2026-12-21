// sub_3C52C @ 0x3c52c size 0x1a0
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __userpurge sub_3C52C@<al>(__int16 a1@<cx>, int a2@<edi>, int a3)
{
  int v3; // edx
  int v4; // eax
  char v5; // al
  char v6; // al
  char v7; // al
  int v8; // eax
  int v9; // eax
  char v10; // al
  __int16 v11; // ax
  __int16 v12; // cx
  __int16 v13; // ax
  int v14; // eax
  int v15; // ecx
  int v16; // eax
  char result; // al

  v3 = *(_DWORD *)(a3 + 36);
  if ( byte_CF1E0 == 1 )
  {
    LOBYTE(a1) = *(_BYTE *)(*(_DWORD *)(a3 + 52) + 13);
    v8 = *(_DWORD *)(a3 + 48);
    LOWORD(v8) = *(char *)(v8 + 13);
    LOWORD(a2) = (char)a1;
    v9 = v8 + a2 - 64;
    if ( (__int16)v9 >= 94 )
    {
      LOWORD(v9) = (unsigned __int8)a1;
      if ( (unsigned __int8)a1 < 0x5Eu )
        v9 = 94;
    }
    if ( (__int16)v9 <= 127 )
    {
      if ( (v9 & 0x8000u) != 0 )
        v9 = 0;
    }
    else
    {
      v9 = 127;
    }
    v10 = sub_3C187(a1, v3, v3, v9 >> 1);
    byte_F45C7 = v10;
    if ( (unsigned __int8)v10 < 0x20u )
    {
      v10 = 32;
      byte_F45C7 = 32;
    }
    if ( (unsigned __int8)v10 >= 0x80u )
    {
      byte_F45C7 = 126 - v10;
      v11 = *(char *)(*(_DWORD *)(a3 + 52) + 15);
      v12 = *(char *)(*(_DWORD *)(a3 + 48) + 15);
      byte_F45C9 = -1;
      *(_BYTE *)(a3 + 2) = 4;
    }
    else
    {
      if ( v10 == 127 )
        byte_F45C7 = -1;
      v11 = *(char *)(*(_DWORD *)(a3 + 52) + 14);
      v12 = *(char *)(*(_DWORD *)(a3 + 48) + 14);
    }
    v13 = v11 + v12 - 64;
    if ( v13 <= 127 )
    {
      if ( v13 < 0 )
        LOBYTE(v13) = 0;
    }
    else
    {
      LOBYTE(v13) = 127;
    }
    byte_F45CA = v13;
    v14 = *(_DWORD *)(a3 + 52);
    v15 = *(_DWORD *)(a3 + 48);
    LOWORD(v14) = *(char *)(v14 + 15);
    LOWORD(v15) = *(char *)(v15 + 15);
    v16 = v14 + v15 - 64;
    if ( (__int16)v16 <= 127 )
    {
      if ( (v16 & 0x8000u) != 0 )
        v16 = 0;
    }
    else
    {
      v16 = 127;
    }
    v7 = sub_3C272(a3, v16 >> 1);
  }
  else
  {
    v4 = *(_DWORD *)(a3 + 48);
    LOWORD(v4) = *(unsigned __int8 *)(v4 + 13);
    if ( (unsigned __int16)v4 > 0x5Eu )
    {
      v4 = *(_DWORD *)(a3 + 52);
      LOWORD(v4) = *(unsigned __int8 *)(v4 + 13);
      if ( (unsigned __int16)v4 < 0x5Eu )
        v4 = 94;
    }
    v5 = sub_3C187(a1, v3, v3, v4 >> 1);
    byte_F45C7 = v5;
    if ( (unsigned __int8)v5 < 0x20u )
    {
      v5 = 32;
      byte_F45C7 = 32;
    }
    if ( (unsigned __int8)v5 >= 0x80u )
    {
      byte_F45C7 = 126 - v5;
      v6 = *(_BYTE *)(*(_DWORD *)(a3 + 48) + 15);
      byte_F45C9 = -1;
      byte_F45CA = v6;
      *(_BYTE *)(a3 + 2) = 4;
    }
    else
    {
      if ( v5 == 127 )
        byte_F45C7 = -1;
      byte_F45CA = *(_BYTE *)(*(_DWORD *)(a3 + 48) + 14);
    }
    v7 = sub_3C272(a3, *(_BYTE *)(*(_DWORD *)(a3 + 48) + 15) >> 1);
  }
  *(_BYTE *)(a3 + 105) = v7;
  *(_BYTE *)(a3 + 111) = v7;
  *(_BYTE *)(a3 + 110) = 80;
  *(_BYTE *)(a3 + 107) = 80;
  result = byte_F45C7;
  *(_BYTE *)(a3 + 108) = byte_F45C7;
  return result;
}

