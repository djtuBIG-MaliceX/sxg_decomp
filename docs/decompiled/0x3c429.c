// sub_3C429 @ 0x3c429 size 0x103
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3C429(int a1, int a2)
{
  int v2; // edi
  __int16 v3; // ax
  int v4; // ecx
  int v5; // edx
  __int16 v6; // ax
  char v7; // dl
  __int16 v8; // ax
  char v9; // al
  char v10; // al
  char result; // al

  v2 = *(_DWORD *)(a1 + 36);
  LOBYTE(v3) = sub_31505(*(_DWORD *)(v2 + 232), *(_BYTE *)(a1 + 127), *(_BYTE *)(a2 + 69));
  LOBYTE(v5) = byte_CF1E0;
  if ( byte_CF1E0 == 1 )
  {
    v4 = *(_DWORD *)(a1 + 48);
    LOWORD(v4) = *(char *)(v4 + 13);
    v3 = (unsigned __int8)v3 + (_WORD)v4 - 64;
    if ( v3 <= 127 )
    {
      if ( v3 < 0 )
        LOBYTE(v3) = 0;
    }
    else
    {
      LOBYTE(v3) = 127;
    }
  }
  byte_F45C7 = sub_3C1E1(v4, v5, v2, v3);
  v6 = *(unsigned __int8 *)(a2 + 70);
  if ( v7 == 1 )
  {
    v6 = v6 + *(char *)(*(_DWORD *)(a1 + 48) + 14) - 64;
    if ( v6 <= 127 )
    {
      if ( v6 < 0 )
        LOBYTE(v6) = 0;
    }
    else
    {
      LOBYTE(v6) = 127;
    }
  }
  byte_F45CA = sub_3C239(v6, a1);
  v8 = (unsigned __int8)sub_3154A(*(_DWORD *)(*(_DWORD *)(a1 + 36) + 232), *(_BYTE *)(a1 + 126), *(_BYTE *)(a2 + 71));
  if ( byte_CF1E0 == 1 )
  {
    v8 = v8 + *(char *)(*(_DWORD *)(a1 + 48) + 15) - 64;
    if ( v8 <= 127 )
    {
      if ( v8 < 0 )
        LOBYTE(v8) = 0;
    }
    else
    {
      LOBYTE(v8) = 127;
    }
  }
  v9 = sub_3C272(a1, v8);
  *(_BYTE *)(a1 + 105) = v9;
  *(_BYTE *)(a1 + 111) = v9;
  v10 = sub_3C2CC(a1, *(_BYTE *)(a2 + 72));
  *(_BYTE *)(a1 + 110) = v10;
  *(_BYTE *)(a1 + 107) = v10;
  result = byte_F45C7;
  *(_BYTE *)(a1 + 108) = byte_F45C7;
  return result;
}

