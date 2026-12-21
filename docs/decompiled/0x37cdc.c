// sub_37CDC @ 0x37cdc size 0x2a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char sub_37CDC()
{
  int v0; // eax

  LOBYTE(v0) = byte_CF17E;
  if ( (unsigned __int8)byte_CF17E < 0x60u )
  {
    v0 = 4 * (unsigned __int8)byte_CF17E / 3;
    byte_CF197 = v0;
  }
  else
  {
    byte_CF17E = 96;
    byte_CF197 = 127;
  }
  return v0;
}

