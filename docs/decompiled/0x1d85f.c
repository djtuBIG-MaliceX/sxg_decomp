// sub_1D85F @ 0x1d85f size 0x22c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1D85F(float a1)
{
  unsigned __int16 v1; // di
  int result; // eax
  int v3; // eax
  __int16 v4; // cx
  __int16 v5; // ax
  __int16 v6; // [esp+14h] [ebp+8h]

  while ( 1 )
  {
    if ( word_CBB82 == 1 )
      v1 = 127;
    else
      v1 = dword_CBB62;
    if ( LOBYTE(a1) == 0 )
      return sub_1D1C3(dword_CBB50, word_CBB56);
    if ( LOBYTE(a1) != 1 )
      break;
    sub_1F3C6(
      COERCE_FLOAT(1),
      COERCE_FLOAT(byte_4834C[13 * HIWORD(dword_CBB50)]),
      COERCE_FLOAT(byte_4834E[13 * HIWORD(dword_CBB50)]),
      COERCE_FLOAT((unsigned __int8)(byte_4834D[13 * HIWORD(dword_CBB50)] + 3)),
      0.0,
      (int)&unk_482B4);
    sub_1F3C6(
      COERCE_FLOAT(1),
      COERCE_FLOAT(byte_4834F[13 * HIWORD(dword_CBB50)]),
      COERCE_FLOAT(byte_48351[13 * HIWORD(dword_CBB50)]),
      COERCE_FLOAT((unsigned __int8)(byte_48350[13 * HIWORD(dword_CBB50)] + 3)),
      0.0,
      (int)&unk_482B8);
    sub_1F3C6(
      COERCE_FLOAT(1),
      COERCE_FLOAT(byte_48352[13 * HIWORD(dword_CBB50)]),
      COERCE_FLOAT(byte_48354[13 * HIWORD(dword_CBB50)]),
      COERCE_FLOAT(byte_48353[13 * HIWORD(dword_CBB50)]),
      0.0,
      (int)&unk_482C4);
    sub_1F3C6(
      COERCE_FLOAT(2),
      COERCE_FLOAT(byte_48355[13 * HIWORD(dword_CBB50)]),
      COERCE_FLOAT(byte_48357[13 * HIWORD(dword_CBB50)]),
      COERCE_FLOAT(byte_48356[13 * HIWORD(dword_CBB50)]),
      COERCE_FLOAT(byte_48358[13 * HIWORD(dword_CBB50)]),
      (int)&unk_482C8);
    LOBYTE(a1) = 2;
  }
  switch ( LOBYTE(a1) )
  {
    case 2u:
      if ( HIWORD(dword_CBB50) == 1 )
        LOBYTE(a1) = 62;
      else
        LOBYTE(a1) = (HIWORD(dword_CBB50) != 3) + 69;
      return sub_1F3C6(COERCE_FLOAT(1), 0.0, COERCE_FLOAT((unsigned __int8)word_CBB54), a1, 0.0, (int)&unk_482C0);
    case 3u:
      return sub_1D1C3(dword_CBB50, word_CBB56);
    case 9u:
      v3 = v1;
      v4 = *(_WORD *)((char *)&unk_4BA10 - v3 * 2);
      v5 = word_4B910[v3];
      word_CBA72 = v4;
      word_CBA6A = v4;
      v6 = v5;
      if ( word_CBB82 == 0 )
        v6 = v5 >> 1;
      word_CBA76 = sub_1EF28(v6);
      word_CBA70 = word_CBA76;
      sub_1F243(1, &unk_48328);
      sub_1F243(1, &unk_4832A);
      sub_1F243(1, &unk_4832C);
      return sub_1F243(1, &unk_4832E);
    case 0xAu:
      return sub_1D597();
    default:
      result = LOBYTE(a1) - 255;
      if ( LOBYTE(a1) == 255 )
      {
        byte_CBB93 = 1;
        sub_1D85F(0.0);
        sub_1D85F(COERCE_FLOAT(1));
        sub_1D85F(COERCE_FLOAT(9));
        result = sub_1D85F(COERCE_FLOAT(10));
        byte_CBB93 = 0;
      }
      break;
  }
  return result;
}

