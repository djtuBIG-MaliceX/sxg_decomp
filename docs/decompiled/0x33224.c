// sub_33224 @ 0x33224 size 0x6b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char sub_33224()
{
  int v0; // eax
  int v1; // eax
  int v2; // eax
  bool v3; // zf

  if ( byte_CF194 == 67 )
    byte_F4543 = 1;
  else
    byte_F4543 = byte_CF1A7;
  v0 = (unsigned __int8)byte_50208[(unsigned __int8)byte_CF1A9];
  if ( byte_50208[(unsigned __int8)byte_CF1A9] == 0 )
  {
    byte_F4542 = 0;
    return v0;
  }
  if ( --v0 == 0 )
    goto LABEL_9;
  v1 = v0 - 1;
  if ( v1 == 0 )
  {
    LOBYTE(v0) = byte_CF1CE;
    goto LABEL_12;
  }
  v2 = v1 - 1;
  if ( v2 == 0 )
  {
    v3 = byte_CF1AA == 8;
    goto LABEL_11;
  }
  v0 = v2 - 1;
  if ( v0 == 0 )
  {
    v3 = byte_CF1B2 == 2;
LABEL_11:
    LOBYTE(v0) = v3;
LABEL_12:
    byte_F4542 = v0;
    return v0;
  }
LABEL_9:
  byte_F4542 = 1;
  return v0;
}

