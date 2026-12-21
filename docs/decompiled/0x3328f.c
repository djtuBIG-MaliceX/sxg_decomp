// sub_3328F @ 0x3328f size 0x46
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char sub_3328F()
{
  sub_38E0F();
  if ( byte_CF1C3 == 0 )
    sub_3909A();
  if ( byte_F4536 != 0 )
  {
    if ( (byte_F4536 & 4) != 0 )
      sub_32F45();
    if ( (byte_F4536 & 2) != 0 )
      sub_32F7C();
    if ( (byte_F4536 & 1) != 0 )
      sub_32FC6();
  }
  return sub_33224();
}

