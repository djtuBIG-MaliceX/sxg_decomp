// __handle_exc @ 0x14bd7 size 0x222
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
BOOL __cdecl _handle_exc(char a1, double *a2, __int16 a3)
{
  int v3; // esi
  int v4; // eax
  double *v5; // ecx
  double v7; // st7
  unsigned __int8 v8; // c0
  unsigned __int8 v9; // c3
  unsigned __int8 v11; // c0
  unsigned __int8 v12; // c3
  BOOL v13; // esi
  double v14; // st7
  int v15; // ecx
  double v16; // st7
  int v17; // eax
  double v19; // [esp+18h] [ebp-10h]
  int v20; // [esp+20h] [ebp-8h] BYREF
  int v21; // [esp+24h] [ebp-4h]

  v3 = a1 & 0x1F;
  v21 = v3;
  if ( (a1 & 8) != 0 && (a3 & 1) != 0 )
  {
    sub_14E5E(1);
    v3 = a1 & 0x17;
    goto LABEL_47;
  }
  if ( (a1 & 4) != 0 && (a3 & 4) != 0 )
  {
    sub_14E5E(4);
    v3 = a1 & 0x1B;
    goto LABEL_47;
  }
  if ( (a1 & 1) != 0 && (a3 & 8) != 0 )
  {
    sub_14E5E(8);
    v4 = a3 & 0xC00;
    if ( (a3 & 0xC00) != 0 )
    {
      switch ( v4 )
      {
        case 1024:
          v5 = a2;
          if ( *a2 <= 0.0 )
            v7 = -dbl_56DC0;
          else
            v7 = dbl_56DD0;
          break;
        case 2048:
          v5 = a2;
          if ( *a2 <= 0.0 )
            v7 = -dbl_56DD0;
          else
            v7 = dbl_56DC0;
          break;
        case 3072:
          v5 = a2;
          v7 = dbl_56DD0;
          if ( (v8 | v9) != 0 )
            v7 = -dbl_56DD0;
          break;
        default:
LABEL_25:
          v3 = a1 & 0x1E;
          goto LABEL_47;
      }
    }
    else
    {
      v5 = a2;
      v7 = dbl_56DC0;
      if ( (v11 | v12) != 0 )
        v7 = -dbl_56DC0;
    }
    *v5 = v7;
    goto LABEL_25;
  }
  if ( (a1 & 2) != 0 && (a3 & 0x10) != 0 )
  {
    v13 = (a1 & 0x10) != 0;
    if ( *a2 == 0.0 )
    {
      v13 = true;
      goto LABEL_44;
    }
    v14 = sub_14887(*a2, &v20);
    v19 = v14;
    v15 = v20 - 1536;
    if ( v20 - 1536 >= -1074 )
    {
      HIWORD(v19) = BYTE6(v19) & 0xF | 0x10;
      if ( v15 < -1021 )
      {
        v17 = -1021 - v15;
        do
        {
          if ( (LOBYTE(v19) & 1) != 0 && !v13 )
            v13 = true;
          LODWORD(v19) >>= 1;
          if ( (BYTE4(v19) & 1) != 0 )
            BYTE3(v19) |= 0x80u;
          HIDWORD(v19) >>= 1;
          --v17;
        }
        while ( v17 != 0 );
      }
      if ( v14 >= 0.0 )
        goto LABEL_42;
      v16 = -v19;
    }
    else
    {
      v16 = v14 * 0.0;
      v13 = true;
    }
    v19 = v16;
LABEL_42:
    *a2 = v19;
LABEL_44:
    if ( v13 )
      sub_14E5E(16);
    v21 &= ~2u;
    v3 = v21;
  }
LABEL_47:
  if ( (a1 & 0x10) != 0 && (a3 & 0x20) != 0 )
  {
    sub_14E5E(32);
    v3 &= ~0x10u;
  }
  return v3 == 0;
}

