// sub_1C372 @ 0x1c372 size 0x285
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1C372(float a1)
{
  int result; // eax
  char v2; // [esp+10h] [ebp+8h]
  char v3; // [esp+10h] [ebp+8h]

  result = LOBYTE(a1);
  if ( LOBYTE(a1) > 8u )
  {
    if ( LOBYTE(a1) == 13 )
      return sub_2028B(byte_CBB6A, &unk_481EA);
    if ( LOBYTE(a1) != 14 )
    {
      result = LOBYTE(a1) - 255;
      if ( LOBYTE(a1) == 255 )
      {
        byte_CBB93 = 1;
        sub_1C372(0.0);
        sub_1C372(COERCE_FLOAT(1));
        sub_1C372(COERCE_FLOAT(2));
        sub_1C372(COERCE_FLOAT(13));
        result = sub_1C372(COERCE_FLOAT(14));
        byte_CBB93 = 0;
      }
      return result;
    }
    if ( word_CBB6C != 0 )
    {
      word_CBA64 = 0;
      word_CBA82 = sub_1EF28(512);
      word_CBA78 = word_CBA82;
      HIWORD(dword_CBB04) = 1024;
      dword_CBAEA = 67240961;
    }
    else
    {
      word_CBA64 = 512;
      word_CBA82 = sub_1EF28(word_CBB82 != 0 ? 512 : 362);
      word_CBA78 = word_CBA82;
      HIWORD(dword_CBB04) = 0;
      LOWORD(dword_CBAEA) = dword_CBB04 + 1;
      HIWORD(dword_CBAEA) = dword_CBB04 + 2;
    }
    sub_1F243(1, &unk_48220);
    sub_1F243(1, &unk_48225);
    sub_1F243(1, &unk_48228);
    sub_1F27F(3, ";-.89");
    sub_1C372(COERCE_FLOAT(5));
    result = 7;
  }
  if ( result >= 7 )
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
  else if ( result != 0 )
  {
    if ( result == 1 )
    {
      v3 = BYTE2(dword_CBB50);
      sub_1BC23((unsigned __int8 *)&unk_481F0, SBYTE2(dword_CBB50));
      return sub_1BC23((unsigned __int8 *)&unk_481F3, v3);
    }
    else if ( result == 2 )
    {
      v2 = (unsigned __int8)word_CBB54 >> 2;
      sub_202BF((unsigned __int8)word_CBB54 >> 2, &unk_481F1);
      return sub_202BF(v2, &unk_481F4);
    }
    else if ( result > 4 )
    {
      if ( word_CBB82 != 0 || (LOBYTE(a1) = 2, word_CBB6C != 0) )
        LOBYTE(a1) = 19;
      sub_1F3C6(
        COERCE_FLOAT(1),
        a1,
        COERCE_FLOAT(BYTE2(dword_CBB58)),
        COERCE_FLOAT((unsigned __int8)word_CBB5C),
        0.0,
        (int)&unk_481D0);
      return sub_1F3C6(
               COERCE_FLOAT(1),
               a1,
               COERCE_FLOAT(BYTE2(dword_CBB58)),
               COERCE_FLOAT((unsigned __int8)word_CBB5C),
               0.0,
               (int)&unk_481D8);
    }
  }
  else
  {
    sub_20264(dword_CBB50, &unk_481E6);
    sub_1BC6A(byte_48200, 1);
    return sub_1BC6A(byte_48204, 1);
  }
  return result;
}

