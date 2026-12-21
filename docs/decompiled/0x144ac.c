// sub_144AC @ 0x144ac size 0x6a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __cdecl sub_144AC(double a1)
{
  double v1; // st7

  if ( (_fpclass(a1) & 0x90) != 0 )
    return 0;
  sub_14755(a1);
  if ( isnan(a1) )
    return 0;
  v1 = a1 / 2.0;
  sub_14755(v1);
  if ( isnan(v1) )
    return 1;
  else
    return 2;
}

