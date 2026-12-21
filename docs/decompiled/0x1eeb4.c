// sub_1EEB4 @ 0x1eeb4 size 0x58
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_1EEB4(unsigned __int16 a1)
{
  int v1; // eax
  int v2; // eax

  switch ( byte_CBB90 )
  {
    case 0:
      return (28901 * a1) >> 16;
    case 1:
      return (28901 * a1) >> 17;
    case 2:
      v2 = 28901 * a1;
      return v2 >> 18;
    case 3:
      v2 = 86703 * a1;
      return v2 >> 18;
    default:
      break;
  }
  LOWORD(v1) = 0;
  return v1;
}

