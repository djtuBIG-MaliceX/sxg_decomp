// sub_1CC4A @ 0x1cc4a size 0x2f3
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1CC4A(unsigned __int8 a1)
{
  unsigned __int16 v1; // cx
  int result; // eax
  int v3; // eax
  __int16 v4; // cx

  v1 = 127;
  if ( word_CBB82 != 1 )
    v1 = dword_CBB62;
  result = a1;
  if ( a1 > 8u )
  {
    switch ( a1 )
    {
      case 9u:
        v3 = 2 * v1;
        v4 = *(_WORD *)((char *)&unk_4BA10 - v3);
        LOWORD(v3) = *(__int16 *)((char *)word_4B910 + v3);
        word_CBA5C = v4;
        word_CBA54 = v4;
        word_CBA5E = v3;
        word_CBA56 = v3;
        sub_1F243(2, &unk_48298);
        return sub_1F243(2, &unk_4829C);
      case 0xAu:
        if ( HIWORD(dword_CBB62) <= 3u )
        {
          word_CBA0C = 512;
          word_CBA06 = 512;
          word_CBA0E = 0;
          word_CBA08 = 0;
          word_CBA10 = 0;
          word_CBA0A = 0;
        }
        else
        {
          if ( HIWORD(dword_CBB62) == 4 )
          {
            word_CBA0E = 512;
            word_CBA08 = 512;
            word_CBA10 = 0;
            word_CBA0A = 0;
          }
          else
          {
            word_CBA0E = 0;
            word_CBA08 = 0;
            word_CBA10 = 512;
            word_CBA0A = 512;
          }
          word_CBA0C = 0;
          word_CBA06 = 0;
        }
        return sub_1F243(6, &unk_48290);
      case 0xCu:
        return sub_2028B(word_CBB68, &unk_48281);
      default:
        result = a1 - 255;
        if ( a1 == 255 )
        {
          byte_CBB93 = 1;
          sub_1CC4A(0);
          sub_1CC4A(1);
          sub_1CC4A(3);
          sub_1CC4A(5);
          sub_1CC4A(7);
          sub_1CC4A(9);
          sub_1CC4A(10);
          result = sub_1CC4A(12);
          byte_CBB93 = 0;
        }
        break;
    }
  }
  else if ( a1 >= 7u )
  {
    sub_1F3C6(
      COERCE_FLOAT(1),
      COERCE_FLOAT(3),
      COERCE_FLOAT((unsigned __int8)word_CBB5E),
      COERCE_FLOAT(byte_CBB60),
      0.0,
      (int)&unk_48274);
    return sub_1F3C6(
             COERCE_FLOAT(1),
             COERCE_FLOAT(3),
             COERCE_FLOAT((unsigned __int8)word_CBB5E),
             COERCE_FLOAT(byte_CBB60),
             0.0,
             (int)&unk_4827C);
  }
  else if ( a1 != 0 )
  {
    if ( a1 <= 2u )
    {
      word_CBA14 = ((unsigned __int16)word_CBB54 << 9) / 127;
      word_CBA16 = HIWORD(dword_CBB50) * (512 - (unsigned __int16)word_CBA14) / 127;
      word_CBA4A = 480 * (unsigned __int16)word_CBB54 / 127;
      word_CBA4C = HIWORD(dword_CBB50) * (512 - (unsigned __int16)word_CBA4A) / 127;
      sub_1F243(2, &unk_48288);
      return sub_1F243(2, &unk_48284);
    }
    else if ( a1 == 3 )
    {
      word_CBA52 = sub_1EE34((unsigned __int16)word_CBB56);
      word_CBA1C = word_CBA52;
      return sub_1F243(2, &unk_4828C);
    }
    else if ( a1 > 4u && a1 <= 6u )
    {
      sub_1F3C6(
        COERCE_FLOAT(1),
        COERCE_FLOAT(2),
        COERCE_FLOAT(BYTE2(dword_CBB58)),
        COERCE_FLOAT((unsigned __int8)word_CBB5C),
        0.0,
        (int)&unk_48270);
      return sub_1F3C6(
               COERCE_FLOAT(1),
               COERCE_FLOAT(2),
               COERCE_FLOAT(BYTE2(dword_CBB58)),
               COERCE_FLOAT((unsigned __int8)word_CBB5C),
               0.0,
               (int)&unk_48278);
    }
  }
  else
  {
    return sub_20264(dword_CBB50, &unk_4827F);
  }
  return result;
}

