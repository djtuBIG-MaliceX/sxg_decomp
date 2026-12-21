// sub_1B666 @ 0x1b666 size 0x33a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1B666(unsigned __int8 a1)
{
  unsigned __int16 v1; // cx
  int result; // eax
  __int16 v3; // di
  __int16 v4; // di
  int v5; // eax
  __int16 *v6; // ecx
  __int16 v7; // ax

  while ( 1 )
  {
    v1 = word_CBB82 == 1 ? 127 : dword_CBB62;
    result = a1;
    if ( a1 > 4u )
      break;
    switch ( a1 )
    {
      case 4u:
        sub_20102(0.0, COERCE_FLOAT((unsigned __int8)dword_CBB58), 64, (int)&unk_481E0);
        return sub_20102(0.0, COERCE_FLOAT((unsigned __int8)dword_CBB58), 64, (int)&unk_481E4);
      case 0u:
        v4 = dword_CBB04;
        if ( word_CBB56 == 1 )
          v4 = HIWORD(dword_CBB04);
        LOWORD(dword_CBAEA) = v4 + sub_1EE5C(dword_CBB50);
        return sub_1F27F(1, "-.89");
      case 1u:
        v3 = HIWORD(dword_CBB04);
        if ( word_CBB56 == 1 )
          v3 = dword_CBB04;
        word_CBAE0 = v3 + sub_1EE5C(SHIWORD(dword_CBB50));
        return sub_1F27F(1, "()34;-.89");
      case 2u:
        if ( word_CBB56 == 1 )
        {
          word_CBA6E = 0;
          word_CBA66 = 0;
          word_CBA6C = sub_1EE34((unsigned __int16)word_CBB54);
          word_CBA68 = word_CBA6C;
        }
        else
        {
          word_CBA6E = sub_1EE34((unsigned __int16)word_CBB54);
          word_CBA66 = word_CBA6E;
          word_CBA6C = 0;
          word_CBA68 = 0;
        }
        return sub_1F243(4, &unk_48210);
      default:
        break;
    }
    result = a1 - 3;
    if ( a1 != 3 )
      return result;
    if ( word_CBB56 != 0 )
    {
      if ( word_CBB56 == 1 )
      {
        word_CBA64 = 512;
        word_CBA6A = 0;
        LOWORD(dword_CBB04) = (0xFFFF - (unsigned __int16)word_CB90E) / 2 + 1;
        HIWORD(dword_CBB04) = 1;
        goto LABEL_16;
      }
      word_CBA64 = 0;
      word_CBA6A = 512;
    }
    else
    {
      word_CBA64 = 512;
      word_CBA6A = 0;
    }
    LOWORD(dword_CBB04) = 1;
    HIWORD(dword_CBB04) = (0xFFFF - (unsigned __int16)word_CB90E) / 2 + 1;
LABEL_16:
    sub_1F243(2, &unk_48220);
    sub_1F27F(1, ":()34;-.89");
    sub_1F27F(1, ";-.89");
    sub_1B666(2);
    a1 = 9;
  }
  if ( a1 == 9 )
  {
    v5 = v1;
    v6 = (__int16 *)((char *)&unk_4BB18 - v5 * 2);
    v7 = word_4BA18[v5];
    word_CBA80 = *v6;
    word_CBA74 = word_CBA80;
    if ( (unsigned __int16)word_CBB56 < 2u )
      v7 >>= 1;
    word_CBA82 = v7;
    word_CBA78 = v7;
    sub_1F243(2, &unk_48224);
    return sub_1F243(2, &unk_48227);
  }
  else if ( a1 > 0xBu )
  {
    if ( a1 <= 0xDu )
    {
      sub_1F3C6(
        COERCE_FLOAT(1),
        COERCE_FLOAT(2),
        COERCE_FLOAT((unsigned __int8)word_CBB68),
        COERCE_FLOAT(byte_CBB6A),
        0.0,
        (int)&unk_481D0);
      return sub_1F3C6(
               COERCE_FLOAT(1),
               COERCE_FLOAT(2),
               COERCE_FLOAT((unsigned __int8)word_CBB68),
               COERCE_FLOAT(byte_CBB6A),
               0.0,
               (int)&unk_481D8);
    }
    else if ( a1 <= 0xFu )
    {
      sub_1F3C6(
        COERCE_FLOAT(1),
        COERCE_FLOAT(3),
        COERCE_FLOAT((unsigned __int8)word_CBB6C),
        COERCE_FLOAT(byte_CBB6E),
        0.0,
        (int)&unk_481D4);
      return sub_1F3C6(
               COERCE_FLOAT(1),
               COERCE_FLOAT(3),
               COERCE_FLOAT((unsigned __int8)word_CBB6C),
               COERCE_FLOAT(byte_CBB6E),
               0.0,
               (int)&unk_481DC);
    }
    else if ( a1 == 255 )
    {
      byte_CBB93 = 1;
      sub_1B666(3);
      sub_1B666(0);
      sub_1B666(1);
      sub_1B666(4);
      sub_1B666(12);
      result = sub_1B666(14);
      byte_CBB93 = 0;
    }
  }
  return result;
}

