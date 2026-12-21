// sub_3E8BD @ 0x3e8bd size 0x46
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3E8BD(__int16 a1)
{
  if ( (_BYTE)a1 == 0 )
    return 1;
  if ( (unsigned __int8)a1 > 8u )
    return 0;
  switch ( HIBYTE(a1) )
  {
    case 'A':
      return byte_528C0[(unsigned __int8)a1];
    case 'B':
      return byte_528CC[(unsigned __int8)a1];
    case 'C':
      return byte_528D8[(unsigned __int8)a1];
    default:
      return 0;
  }
}

