// sub_20494 @ 0x20494 size 0xaa
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_20494(unsigned __int8 a1, int a2)
{
  char result; // al

  while ( a1 != 0 )
  {
    if ( a1 == 1 )
    {
      sub_1966D(1, COERCE_FLOAT(255), SHIWORD(a2));
      sub_1F363(1);
      result = sub_1632B(1);
      byte_CBBAD = result;
      return result;
    }
    if ( a1 == 2 )
    {
      sub_1966D(2, COERCE_FLOAT(255), a2);
      sub_1F363(2);
      result = sub_1632B(2);
      LOBYTE(dword_CBBAE) = result;
      return result;
    }
    result = a1 + 1;
    if ( a1 != 255 )
      return result;
    sub_20494(0, a2);
    sub_20494(1, a2);
    a1 = 2;
  }
  sub_1966D(0, COERCE_FLOAT(255), HIBYTE(a2));
  sub_1F363(0);
  result = sub_1632B(0);
  byte_CBBAC = result;
  return result;
}

