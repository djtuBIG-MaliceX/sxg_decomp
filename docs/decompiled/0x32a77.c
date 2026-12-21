// sub_32A77 @ 0x32a77 size 0x149
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_32A77(int a1, _BYTE *a2)
{
  int v2; // ebx
  unsigned __int16 v3; // ax
  unsigned __int16 v4; // dx
  __int16 v5; // di
  unsigned __int16 v6; // dx
  int v7; // eax
  __int16 v8; // ax
  __int16 v9; // di
  __int16 v10; // ax
  int v11; // eax
  unsigned __int8 v12; // al
  bool v13; // zf
  char v15; // [esp-4h] [ebp-10h]

  v2 = *(_DWORD *)(a1 + 36);
  if ( *(_BYTE *)(a1 + 5) == 0 || *(_BYTE *)(a1 + 139) != 0 )
    *(_BYTE *)(a1 + 12) = 0;
  else
    *(_BYTE *)(a1 + 12) = 2;
  v3 = (unsigned __int8)a2[8];
  if ( a2[8] != 0 )
    v3 = ((3 * (unsigned __int8)a2[8]) >> 2) + 3;
  v4 = *(unsigned __int8 *)(v2 + 23);
  v5 = (unsigned __int8)byte_4DF90[(__int16)(v4 + 2 * byte_CF24D)];
  if ( v4 < 0x40u )
  {
    if ( (__int16)v3 <= v5 )
      goto LABEL_13;
  }
  else if ( v4 == 64 || (__int16)v3 >= v5 )
  {
LABEL_13:
    *(_BYTE *)(a1 + 97) = v3;
    if ( *a2 == 0xFF )
    {
      v6 = *(_WORD *)(*(_DWORD *)(v2 + 232) + 104);
      if ( v6 > v3 )
      {
        *(_BYTE *)(a1 + 104) = HIBYTE(v6);
        *(_BYTE *)(a1 + 97) = v6;
        v3 = v6;
      }
    }
    else
    {
      *(_BYTE *)(a1 + 104) = 0;
      *(_BYTE *)(a1 + 97) = v3;
    }
    if ( v3 == 0 && a2[9] == 0 )
      *(_BYTE *)(a1 + 12) = 2;
    v7 = *(unsigned __int8 *)(v2 + 22);
    if ( byte_CF1E0 == 1 )
      v8 = byte_4E110[v7];
    else
      v8 = byte_4E190[v7];
    v9 = (unsigned __int8)a2[10];
    if ( v8 >= v9 || *(_BYTE *)(a1 + 11) != 0 )
    {
      v12 = 2 * v8;
      *(_BYTE *)(a1 + 98) = v12;
      v11 = v12 / ((unsigned __int8)a2[9] + 1);
      if ( (_WORD)v11 == 0 )
        LOWORD(v11) = 1;
      if ( (__int16)v11 > 5 )
      {
        v15 = 5;
        goto LABEL_37;
      }
    }
    else
    {
      if ( byte_CF1E0 == 1 )
      {
        v10 = v9 + v8;
        if ( v10 < 0 )
          LOBYTE(v10) = 0;
      }
      else
      {
        LOBYTE(v10) = a2[10];
      }
      *(_BYTE *)(a1 + 98) = v10;
      v11 = (unsigned __int8)v10 / ((unsigned __int8)a2[9] + 1);
      if ( (_WORD)v11 == 0 )
        LOWORD(v11) = 1;
      if ( (__int16)v11 > 20 )
      {
        v15 = 20;
LABEL_37:
        LOBYTE(v11) = v15;
      }
    }
    v13 = *(_BYTE *)(a1 + 12) == 0;
    *(_BYTE *)(a1 + 99) = v11;
    if ( v13 )
    {
      *(_BYTE *)(a1 + 100) = 0;
    }
    else
    {
      LOBYTE(v11) = *(_BYTE *)(a1 + 98);
      *(_BYTE *)(a1 + 100) = v11;
    }
    *(_WORD *)(a1 + 20) = 0;
    return v11;
  }
  v3 = (unsigned __int8)byte_4DF90[(__int16)(v4 + 2 * byte_CF24D)];
  goto LABEL_13;
}

