// sub_14887 @ 0x14887 size 0xba
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
// local variable allocation has failed, the output may be wrong!
double __cdecl sub_14887(double a1, int *a2)
{
  double result; // st7
  int v3; // edx
  int v4; // edx
  BOOL v5; // eax

  if ( a1 == 0.0 )
  {
    result = 0.0;
    v3 = 0;
  }
  else if ( (HIWORD(a1) & 0x7FF0) == 0 && ((HIDWORD(a1) & 0xFFFFF) != 0 || LODWORD(a1) != 0) )
  {
    v4 = -1021;
    v5 = a1 < 0.0;
    while ( (BYTE6(a1) & 0x10) == 0 )
    {
      HIDWORD(a1) *= 2;
      if ( SBYTE3(a1) < 0 )
        HIDWORD(a1) |= 1u;
      LODWORD(a1) *= 2;
      --v4;
    }
    BYTE6(a1) &= ~0x10u;
    if ( v5 )
      HIBYTE(a1) |= 0x80u;
    result = sub_14802(a1, 0);
  }
  else
  {
    result = sub_14802(a1, 0);
    v3 = ((*(_DWORD *)((char *)&a1 + 6) >> 4) & 0x7FF) - 1022;
  }
  *a2 = v3;
  return result;
}

