// sub_376C6 @ 0x376c6 size 0x8e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_376C6(char *a1)
{
  __int16 v1; // bx
  unsigned __int8 v2; // al
  __int16 v3; // ax
  unsigned __int8 v4; // cl

  LOBYTE(v1) = byte_CF1DC;
  if ( byte_CF1DC != 0 )
  {
    v2 = a1[11];
    if ( v2 == 0 )
      goto LABEL_8;
    v3 = (unsigned __int16)(((unsigned __int8)byte_CF1DC + 1) * (v2 + 1)) >> 7;
    if ( v3 == 0 )
      v3 = 1;
    v4 = a1[108];
    if ( v4 != 0 )
    {
      v1 = (unsigned __int16)(v3 * (v4 + 1)) >> 7;
      if ( v1 == 0 )
        LOBYTE(v1) = 1;
    }
    else
    {
LABEL_8:
      LOBYTE(v1) = 0;
    }
  }
  a1[282] = v1;
  if ( byte_CF1C3 == 0 && a1[220] == byte_CF1C4 )
  {
    LOBYTE(v1) = 0x80;
    sub_3878F(a1[11], a1[108]);
  }
  a1[283] = v1;
}

