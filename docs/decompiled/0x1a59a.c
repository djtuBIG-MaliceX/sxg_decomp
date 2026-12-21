// sub_1A59A @ 0x1a59a size 0x267
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1A59A(unsigned __int8 a1)
{
  int result; // eax
  __int16 v2; // cx
  __int16 v3; // ax
  __int16 v4; // ax
  char v5; // [esp+Ch] [ebp+8h]

  while ( 1 )
  {
    result = a1;
    if ( a1 <= 6u )
    {
      if ( a1 >= 5u )
      {
        sub_1F3C6(
          COERCE_FLOAT(1),
          COERCE_FLOAT(18),
          COERCE_FLOAT(byte_CBB3A),
          COERCE_FLOAT(byte_CBB3C),
          0.0,
          (int)&unk_481A0);
        return sub_1F3C6(
                 COERCE_FLOAT(1),
                 COERCE_FLOAT(18),
                 COERCE_FLOAT(byte_CBB3A),
                 COERCE_FLOAT(byte_CBB3C),
                 0.0,
                 (int)&unk_481A8);
      }
      switch ( a1 )
      {
        case 0u:
          return sub_20264(word_CBB30[0], "\t%4");
        case 1u:
          v5 = byte_CBB32;
          sub_202BF(byte_CBB32, &unk_481B4);
          return sub_202BF(v5, &unk_481B5);
        case 2u:
          word_CB994 = sub_1EE34((unsigned __int16)word_CBB34);
          word_CB9AE = word_CB994;
          return sub_1F243(2, &unk_481B8);
        default:
          break;
      }
      result = a1 - 3;
      if ( a1 != 3 )
        return result;
      goto LABEL_12;
    }
    if ( a1 < 7u )
      return result;
    if ( a1 <= 8u )
    {
      sub_1F3C6(
        COERCE_FLOAT(1),
        COERCE_FLOAT(3),
        COERCE_FLOAT(byte_CBB3E),
        COERCE_FLOAT(byte_CBB40),
        0.0,
        (int)&unk_481A4);
      return sub_1F3C6(
               COERCE_FLOAT(1),
               COERCE_FLOAT(3),
               COERCE_FLOAT(byte_CBB3E),
               COERCE_FLOAT(byte_CBB40),
               0.0,
               (int)"@?A\t%4");
    }
    if ( a1 == 13 )
      return sub_2028B(byte_CBB4A, "%4");
    if ( a1 != 14 )
      break;
LABEL_12:
    v2 = sub_1EE5C(word_4BB20[(unsigned __int16)word_CBB36]);
    v3 = dword_CBAC6;
    word_CBAA2 = dword_CBAC6 + v2 + 1;
    word_CBAA4 = dword_CBAC6 + v2 + 2;
    if ( word_CBB4C == 1 )
    {
      word_CB9B0 = 0;
      v3 = ((unsigned __int16)word_CB90E - *(unsigned __int16 *)((char *)&dword_CB909 + 3) - 1) / 2 + 1;
      word_CBABC = v3;
    }
    else
    {
      word_CBABC = 0;
      word_CB9B0 = 512;
    }
    v4 = v2 + v3;
    word_CBAAC = v4 + 1;
    word_CBAAE = v4 + 2;
    sub_1F243(1, &unk_481C6);
    sub_1F27F(2, &unk_481BD);
    sub_1F27F(3, &unk_481C1);
    sub_1A59A(5);
    a1 = 7;
  }
  if ( a1 == 255 )
  {
    word_CB9E2 = sub_1EF0C(512);
    word_CB9D0 = word_CB9E2;
    byte_CBB93 = 1;
    sub_1A59A(0);
    sub_1A59A(1);
    sub_1A59A(2);
    sub_1A59A(3);
    result = sub_1A59A(13);
    byte_CBB93 = 0;
  }
  return result;
}

