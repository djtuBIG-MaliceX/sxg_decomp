// sub_31085 @ 0x31085 size 0x2c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_31085(int a1)
{
  unsigned int i; // ecx

  for ( i = 0; i < 0x20; ++i )
  {
    if ( a1 < 0 )
      break;
    a1 *= 2;
  }
  return (unsigned __int8)byte_4DEC8[HIBYTE(a1) & 0x7F] - (i << 8) + 7936;
}

