// sub_36529 @ 0x36529 size 0x95
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __usercall sub_36529@<al>(int a1@<eax>)
{
  unsigned __int8 v2; // al
  int v3; // eax
  char *v4; // edi
  int v5; // eax
  int v6; // eax
  int v7; // eax
  char v8; // cl
  int v9; // eax
  char v10; // al
  char v12; // [esp-4h] [ebp-Ch]

  *(_WORD *)(a1 + 60) = *(_WORD *)(a1 + 62);
  v2 = *(_BYTE *)(a1 + 6) + 1;
  *(_BYTE *)(a1 + 6) = v2;
  v3 = v2 - 1;
  v4 = *(char **)(a1 + 44);
  if ( v3 != 0 )
  {
    v5 = v3 - 1;
    if ( v5 != 0 )
      return v5;
  }
  else
  {
    if ( v4[27] != v4[28] )
    {
      LOWORD(v6) = sub_36411((_BYTE *)a1, v4[23], 64);
      *(_WORD *)(a1 + 64) = v6;
      LOBYTE(v6) = v4[28];
      goto LABEL_6;
    }
    *(_BYTE *)(a1 + 6) = 2;
  }
  LOBYTE(v5) = v4[28];
  if ( (_BYTE)v5 == v4[29] )
  {
    *(_BYTE *)(a1 + 6) = 3;
    return v5;
  }
  v7 = *(_DWORD *)(a1 + 36);
  v8 = *(_BYTE *)(v7 + 27);
  v9 = *(_DWORD *)(v7 + 232);
  v12 = v8;
  if ( *(_BYTE *)(v9 + 2) == 0xFF )
    v10 = sub_315EA(v9, *(_BYTE *)(a1 + 126));
  else
    v10 = v4[24];
  LOWORD(v6) = sub_36411((_BYTE *)a1, v10, v12);
  *(_WORD *)(a1 + 64) = v6;
  LOBYTE(v6) = v4[29];
LABEL_6:
  LOBYTE(v5) = sub_3648F(v6, (int)v4, a1);
  return v5;
}

