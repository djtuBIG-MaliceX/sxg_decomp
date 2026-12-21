// sub_38FA0 @ 0x38fa0 size 0x96
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __usercall sub_38FA0@<al>(int a1@<esi>)
{
  int v1; // eax
  int v2; // ecx

  LOBYTE(v1) = sub_38EBA(a1);
  if ( (_BYTE)v1 != byte_F4906 )
  {
    byte_F4907 = v1;
    if ( (char)v1 < byte_F4906 )
      byte_F4906 -= 4;
    else
      byte_F4906 += 4;
    LOBYTE(v1) = byte_CF1A9;
    if ( byte_CF1A9 != 0 )
    {
      if ( (unsigned __int8)byte_CF1A9 > 0x44u )
      {
        if ( (unsigned __int8)byte_CF1A9 <= 0x47u )
          goto LABEL_12;
        if ( (unsigned __int8)byte_CF1A9 <= 0x48u )
          goto LABEL_13;
        if ( (unsigned __int8)byte_CF1A9 <= 0x4Bu )
        {
LABEL_12:
          LOBYTE(v2) = byte_CF1AC;
          word_F48C0[0] = (char)sub_38F80(v1, v2);
          LOBYTE(v1) = sub_3F0AC(2, 0);
          return v1;
        }
        if ( byte_CF1A9 == 78 )
        {
          LOBYTE(v2) = byte_CF1B0;
          word_F48C4 = (char)sub_38F80(v1, v2);
          LOBYTE(v1) = sub_3F0AC(2, 2);
          return v1;
        }
      }
LABEL_13:
      LOBYTE(v2) = byte_CF1BE;
      word_F48D2 = (char)sub_38F80(v1, v2);
      LOBYTE(v1) = sub_3F0AC(2, 9);
    }
  }
  return v1;
}

