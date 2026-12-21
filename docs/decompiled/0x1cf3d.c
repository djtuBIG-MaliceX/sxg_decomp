// sub_1CF3D @ 0x1cf3d size 0x151
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned __int8 __stdcall sub_1CF3D(unsigned __int8 a1)
{
  unsigned __int8 result; // al
  int v2; // ebx
  int v3; // ebx

  result = a1;
  if ( a1 != 0 )
  {
    if ( a1 <= 3u )
      return sub_1F3C6(
               COERCE_FLOAT(2),
               COERCE_FLOAT(10),
               COERCE_FLOAT(BYTE2(dword_CBB50)),
               COERCE_FLOAT((unsigned __int8)word_CBB54),
               COERCE_FLOAT((unsigned __int8)word_CBB56),
               (int)&unk_482C8);
    if ( a1 == 4 )
    {
LABEL_11:
      v2 = ((__int16)dword_CBB58 - 64) / 2;
      sub_1F3C6(
        COERCE_FLOAT(1),
        COERCE_FLOAT(3),
        COERCE_FLOAT((unsigned __int8)word_CBB5C),
        COERCE_FLOAT((unsigned __int8)(v2 + 64)),
        0.0,
        (int)&unk_482C0);
      return sub_1F3C6(
               COERCE_FLOAT(1),
               COERCE_FLOAT(3),
               COERCE_FLOAT((unsigned __int8)word_CBB5C),
               COERCE_FLOAT((unsigned __int8)(dword_CBB58 - v2)),
               0.0,
               (int)&unk_482C4);
    }
    if ( a1 != 5 )
    {
      if ( a1 == 6 )
        goto LABEL_11;
      if ( a1 == 0xFF )
      {
        byte_CBB93 = 1;
        sub_1CF3D(0);
        sub_1CF3D(1);
        result = sub_1CF3D(4);
        if ( word_CBB82 == 1 )
        {
          word_CB9EC = 512;
          word_CB9EA = 512;
        }
        else
        {
          word_CB9EC = 256;
          word_CB9EA = 256;
        }
        byte_CBB93 = 0;
      }
      return result;
    }
  }
  v3 = ((__int16)dword_CBB50 - 64) / 2;
  sub_1F3C6(
    COERCE_FLOAT(1),
    COERCE_FLOAT(2),
    COERCE_FLOAT(BYTE2(dword_CBB58)),
    COERCE_FLOAT((unsigned __int8)(v3 + 64)),
    0.0,
    (int)&unk_482B4);
  return sub_1F3C6(
           COERCE_FLOAT(1),
           COERCE_FLOAT(2),
           COERCE_FLOAT(BYTE2(dword_CBB58)),
           COERCE_FLOAT((unsigned __int8)(dword_CBB50 - v3)),
           0.0,
           (int)&unk_482B8);
}

