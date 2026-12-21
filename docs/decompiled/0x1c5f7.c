// sub_1C5F7 @ 0x1c5f7 size 0x2c6
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1C5F7(unsigned __int8 a1)
{
  int result; // eax
  int v2; // eax
  char v3; // al
  char v4; // [esp+8h] [ebp-4h]
  char v5; // [esp+14h] [ebp+8h]
  char v6; // [esp+14h] [ebp+8h]

  result = a1;
  if ( a1 <= 3u )
  {
    while ( 1 )
    {
      if ( result != 3 )
      {
        if ( result != 0 )
        {
          v2 = result - 1;
          if ( v2 != 0 )
          {
            result = v2 - 1;
            if ( result == 0 )
            {
              if ( word_CBB56 == 3 || word_CBB56 == 4 )
                v5 = (unsigned __int8)word_CBB54 >> 2;
              else
                v5 = 0;
              sub_202BF(v5, &unk_481F1);
              return sub_202BF(v5, &unk_481F4);
            }
          }
          else
          {
            v3 = BYTE2(dword_CBB50);
            if ( (unsigned __int16)word_CBB56 >= 5u )
              v3 = -BYTE2(dword_CBB50);
            v6 = v3;
            sub_1BC23((unsigned __int8 *)&unk_481F0, v3);
            return sub_1BC23((unsigned __int8 *)&unk_481F3, v6);
          }
        }
        else
        {
          result = sub_20264(dword_CBB50, &unk_481E6);
          if ( (unsigned __int16)word_CBB56 < 5u )
          {
            sub_1BC6A(byte_48200, 1);
            return sub_1BC6A(byte_48204, 1);
          }
        }
        return result;
      }
      if ( (unsigned __int16)word_CBB56 < 5u )
        break;
      sub_2028B(64, &unk_481E8);
      sub_2028B(124, &unk_481EA);
      word_CBA06 = 1023;
      word_CB9F2 = 1023;
      word_CBA08 = 1023;
      word_CB9F4 = 1023;
      word_CBA04 = 832;
      word_CB9EE = 832;
      word_CBA0A = 512;
      word_CB9F6 = 512;
      sub_1F243(4, byte_48200);
      sub_1F243(4, byte_48204);
LABEL_18:
      sub_1C5F7(1);
      result = 2;
    }
    if ( word_CBB56 == 0 )
    {
      v4 = 124;
      goto LABEL_15;
    }
    if ( word_CBB56 == 1 )
    {
      a1 = 84;
    }
    else
    {
      if ( word_CBB56 == 2 )
      {
        v4 = 84;
        goto LABEL_15;
      }
      if ( word_CBB56 != 3 )
      {
        if ( word_CBB56 == 4 )
        {
          v4 = 94;
LABEL_15:
          a1 = 64;
        }
LABEL_16:
        sub_2028B(a1, &unk_481E8);
        sub_2028B(v4, &unk_481EA);
        sub_1BC6A(byte_48200, 1);
        sub_1BC6A(byte_48204, 1);
        goto LABEL_18;
      }
      a1 = 94;
    }
    v4 = 64;
    goto LABEL_16;
  }
  if ( a1 >= 5u )
  {
    if ( a1 <= 6u )
    {
      sub_1F3C6(
        COERCE_FLOAT(1),
        COERCE_FLOAT(2),
        COERCE_FLOAT(BYTE2(dword_CBB58)),
        COERCE_FLOAT((unsigned __int8)word_CBB5C),
        0.0,
        (int)&unk_481D0);
      return sub_1F3C6(
               COERCE_FLOAT(1),
               COERCE_FLOAT(2),
               COERCE_FLOAT(BYTE2(dword_CBB58)),
               COERCE_FLOAT((unsigned __int8)word_CBB5C),
               0.0,
               (int)&unk_481D8);
    }
    else if ( a1 <= 8u )
    {
      sub_1F3C6(
        COERCE_FLOAT(1),
        COERCE_FLOAT(3),
        COERCE_FLOAT((unsigned __int8)word_CBB5E),
        COERCE_FLOAT(byte_CBB60),
        0.0,
        (int)&unk_481D4);
      return sub_1F3C6(
               COERCE_FLOAT(1),
               COERCE_FLOAT(3),
               COERCE_FLOAT((unsigned __int8)word_CBB5E),
               COERCE_FLOAT(byte_CBB60),
               0.0,
               (int)&unk_481DC);
    }
    else if ( a1 == 255 )
    {
      word_CBA82 = sub_1EF28(word_CBB82 != 0 ? 724 : 362);
      word_CBA78 = word_CBA82;
      byte_CBB93 = 1;
      sub_1C5F7(0);
      sub_1C5F7(3);
      sub_1C5F7(5);
      result = sub_1C5F7(7);
      byte_CBB93 = 0;
    }
  }
  return result;
}

