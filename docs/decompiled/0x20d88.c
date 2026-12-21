// sub_20D88 @ 0x20d88 size 0x32d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_20D88(unsigned __int16 a1)
{
  double v1; // st7
  bool v2; // zf
  bool v3; // cc
  int v4; // eax
  double v5; // st7
  double v6; // st7
  double v7; // st7
  int v8; // eax
  float *v9; // ecx
  double v10; // st7
  double v11; // st7
  int v12; // eax
  double v13; // st7

  v1 = 4.0;
  if ( byte_CBB90 != 0 )
  {
    switch ( byte_CBB90 )
    {
      case 1:
        flt_CC370 = 2.0;
        dword_CC374 = 1149239296;
        break;
      case 2:
        flt_CC370 = 4.0;
        dword_CC374 = 1140850688;
        break;
      case 3:
        sub_27FDC(4.0, 3.0);
        flt_CC370 = 4.0;
        dword_CC374 = 1153433600;
        v1 = 4.0;
        break;
      default:
        break;
    }
  }
  else
  {
    dword_CC374 = 1157627904;
    flt_CC370 = 1.0;
  }
  if ( a1 > 0x1Au )
  {
    if ( a1 != 40 && a1 != 55 )
    {
      v2 = a1 == 190;
      goto LABEL_21;
    }
LABEL_58:
    v7 = *(float *)&dword_CC374;
    goto LABEL_59;
  }
  switch ( a1 )
  {
    case 1u:
    case 0xDu:
      flt_CBBBC = flt_CC0A4 * flt_CC074;
      return;
    case 9u:
      flt_CBBB8[a1] = flt_CC370 * flt_CC070[a1] * v1;
      return;
    case 0x1Au:
      goto LABEL_58;
    default:
      break;
  }
  v2 = a1 == 22;
LABEL_21:
  if ( v2 )
  {
    flt_CBEB0 = flt_CC0C8 * flt_CC368;
    return;
  }
  if ( byte_CB908 == 0 )
  {
    switch ( a1 )
    {
      case 0x6Du:
      case 0x70u:
        goto LABEL_51;
      case 0x71u:
      case 0x7Bu:
      case 0x8Au:
      case 0x8Fu:
        v12 = a1;
        v9 = &flt_CBBB8[v12];
        v13 = 1.0 - flt_CC370 * flt_CC070[v12] * v1;
        flt_CBBB8[v12] = v13;
        if ( v13 >= 0.0 )
          return;
        v11 = 0.0;
        goto LABEL_56;
      case 0x72u:
      case 0x7Cu:
      case 0x8Bu:
      case 0x90u:
        v8 = a1;
        v9 = &flt_CBBB8[v8];
        v10 = v1 * (flt_CC370 * flt_CC070[v8]);
        flt_CBBB8[v8] = v10;
        if ( v10 <= 1.0 )
          return;
        v11 = 1.0;
LABEL_56:
        *v9 = v11;
        break;
      case 0x75u:
      case 0x76u:
      case 0x85u:
      case 0x86u:
      case 0x95u:
      case 0x96u:
      case 0xA5u:
        goto LABEL_58;
      case 0x77u:
        flt_CBBB8[a1] = flt_CC370 * flt_CC070[a1] * v1;
LABEL_51:
        flt_CBEB4 = flt_CC230 * flt_CC224 * flt_CC24C * flt_CC370 * v1;
        break;
      default:
        return;
    }
    return;
  }
  if ( byte_CB908 != 1 )
  {
    if ( byte_CB908 == 2 )
    {
      if ( a1 == 118 || a1 == 122 || a1 == 125 || a1 == 128 )
      {
        flt_CBD90 = flt_CC270 * flt_CC264 * flt_CC258 * flt_CC248;
        return;
      }
      if ( a1 <= 0x90u )
        return;
      if ( a1 > 0x96u )
      {
        if ( a1 == 161 )
          LODWORD(flt_CBE3C) = unk_CC2F4;
        return;
      }
      v6 = flt_CC2C8 + flt_CC2C4 + flt_CC2C0 + flt_CC2BC + flt_CC2B8 + flt_CC2B4;
    }
    else
    {
      if ( byte_CB908 != 3 )
        return;
      if ( a1 != 126 )
      {
        if ( a1 <= 0x85u )
          return;
        v3 = a1 <= 0x87u;
        goto LABEL_29;
      }
      flt_CBDB0 = flt_CC370 * *(float *)algn_CC268 * v1;
      v6 = flt_CC370 * 0.00390625;
    }
    flt_CBEB4 = v6;
    return;
  }
  if ( a1 == 121 )
  {
    v7 = flt_CC370;
LABEL_59:
    v4 = a1;
    v5 = v7 * flt_CC070[v4];
    goto LABEL_60;
  }
  if ( a1 > 0x81u )
  {
    if ( a1 <= 0x83u )
      goto LABEL_30;
    if ( a1 > 0x9Cu )
    {
      v3 = a1 <= 0x9Eu;
LABEL_29:
      if ( v3 )
      {
LABEL_30:
        v4 = a1;
        v5 = flt_CC070[v4] * 8.0;
LABEL_60:
        flt_CBBB8[v4] = v5;
      }
    }
  }
}

