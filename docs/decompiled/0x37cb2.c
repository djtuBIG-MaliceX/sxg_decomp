// sub_37CB2 @ 0x37cb2 size 0x2a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char sub_37CB2()
{
  int v0; // eax

  LOBYTE(v0) = byte_CF17D;
  if ( (unsigned __int8)byte_CF17D <= 0x2Fu )
  {
    v0 = 8 * (unsigned __int8)byte_CF17D / 3;
    byte_CF196 = v0;
  }
  else
  {
    byte_CF17D = 47;
    byte_CF196 = 127;
  }
  return v0;
}

