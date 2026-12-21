// sub_3909A @ 0x3909a size 0x36
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void sub_3909A()
{
  unsigned __int8 v0; // al

  if ( byte_CF1C3 == 0 && byte_CF1C4 != 127 )
  {
    v0 = byte_502C8[(unsigned __int8)byte_CF1C4];
    if ( v0 < 0x40u )
      sub_38FA0((int)&byte_CF260[288 * v0]);
  }
}

