// sub_1BB73 @ 0x1bb73 size 0xb0
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned __int8 __stdcall sub_1BB73(unsigned __int8 a1)
{
  unsigned __int8 result; // al

  result = a1;
  if ( a1 <= 1u )
  {
    sub_1F3C6(
      COERCE_FLOAT(1),
      COERCE_FLOAT(2),
      COERCE_FLOAT((unsigned __int8)dword_CBB50),
      COERCE_FLOAT(BYTE2(dword_CBB50)),
      0.0,
      (int)&unk_481D0);
    return sub_1F3C6(
             COERCE_FLOAT(1),
             COERCE_FLOAT(2),
             COERCE_FLOAT((unsigned __int8)dword_CBB50),
             COERCE_FLOAT(BYTE2(dword_CBB50)),
             0.0,
             (int)&unk_481D8);
  }
  else if ( a1 <= 3u )
  {
    sub_1F3C6(
      COERCE_FLOAT(1),
      COERCE_FLOAT(3),
      COERCE_FLOAT((unsigned __int8)word_CBB54),
      COERCE_FLOAT((unsigned __int8)word_CBB56),
      0.0,
      (int)&unk_481D4);
    return sub_1F3C6(
             COERCE_FLOAT(1),
             COERCE_FLOAT(3),
             COERCE_FLOAT((unsigned __int8)word_CBB54),
             COERCE_FLOAT((unsigned __int8)word_CBB56),
             0.0,
             (int)&unk_481DC);
  }
  else if ( a1 == 0xFF )
  {
    byte_CBB93 = 1;
    sub_1BB73(0);
    result = sub_1BB73(2);
    byte_CBB93 = 0;
  }
  return result;
}

