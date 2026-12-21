// sub_1EE5C @ 0x1ee5c size 0x58
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_1EE5C(unsigned __int16 a1)
{
  int v1; // eax
  int v2; // eax

  switch ( byte_CBB90 )
  {
    case 0:
      return (18063 * a1) >> 12;
    case 1:
      return (18063 * a1) >> 13;
    case 2:
      v2 = 18063 * a1;
      return v2 >> 14;
    case 3:
      v2 = 54189 * a1;
      return v2 >> 14;
    default:
      break;
  }
  LOWORD(v1) = 0;
  return v1;
}

