// sub_377B6 @ 0x377b6 size 0x17c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_377B6(int a1)
{
  int v2; // edx
  __int16 v3; // ax
  unsigned __int8 v4; // cl
  int v5; // eax
  __int16 v6; // si
  char v7; // cl
  int v8; // eax
  __int16 v10; // [esp+14h] [ebp+8h]
  __int16 v11; // [esp+14h] [ebp+8h]
  __int16 v12; // [esp+14h] [ebp+8h]

  v2 = *(_DWORD *)(a1 + 36);
  v10 = *(unsigned __int8 *)(a1 + 117);
  if ( v10 == 0 )
    goto LABEL_34;
  if ( *(_BYTE *)(a1 + 3) == 0 )
    goto LABEL_11;
  LOBYTE(v3) = *(_BYTE *)(*(_DWORD *)(a1 + 48) + 2);
  if ( (_BYTE)v3 == 0 )
  {
    v10 = 0;
LABEL_11:
    if ( v10 == 0 )
      goto LABEL_34;
    goto LABEL_12;
  }
  if ( byte_CF1E0 == 1 && *(_BYTE *)(v2 + 7) == 1 )
    v3 = *(unsigned __int8 *)(*(_DWORD *)(a1 + 52) + 2);
  else
    v3 = (unsigned __int8)v3;
  v10 = (unsigned __int16)(v10 * (v3 + 1)) >> 7;
  if ( v10 == 0 )
    v10 = 1;
LABEL_12:
  v4 = *(_BYTE *)(v2 + 283);
  if ( v4 == 0 )
  {
    v10 = 0;
    goto LABEL_36;
  }
  if ( *(_BYTE *)(a1 + 3) != 0 && byte_CF1C3 == 0 && *(_BYTE *)(v2 + 220) == byte_CF1C4 )
  {
    v5 = *(_BYTE *)(v2 + 7) == 1 ? *(_DWORD *)(a1 + 52) : *(_DWORD *)(a1 + 48);
    if ( *(_BYTE *)(v5 + 7) != 0 )
      v4 = *(_BYTE *)(v2 + 282);
  }
  v6 = (unsigned __int16)(v10 * v4) >> 7;
  v11 = v6;
  if ( v6 == 0 )
  {
    v6 = 1;
    v11 = 1;
  }
  v7 = *(_BYTE *)(v2 + 78);
  if ( v7 != 64 && *(_BYTE *)(a1 + 3) == 0 )
  {
    LOBYTE(v8) = *(_BYTE *)(a1 + 4) - 36;
    if ( (unsigned __int8)v8 <= 0x3Du )
    {
      v8 = (char)v8;
      LOBYTE(v8) = *(_BYTE *)((char)v8 + v2 + 112);
      if ( (_BYTE)v8 != 0 )
      {
        LOWORD(v8) = (unsigned __int8)v8;
        v6 += sub_37754(v7, v8);
        v11 = v6;
      }
    }
  }
  if ( (*(_BYTE *)(v2 + 278) & 4) != 0 )
    v10 = sub_34394(v2) + v6;
  else
    v10 = *(_WORD *)(v2 + 270) + v11;
  if ( v10 < 0 )
    v10 = 0;
LABEL_34:
  if ( v10 > 128 )
    v10 = 128;
LABEL_36:
  v12 = *(unsigned __int8 *)(a1 + 118) + *(unsigned __int8 *)(a1 + 119) + (unsigned __int8)byte_4F990[v10];
  if ( v12 > 127 )
    LOBYTE(v12) = 127;
  return 2 * v12;
}

