// sub_3E97E @ 0x3e97e size 0x52
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3E97E(__int16 a1)
{
  if ( (_BYTE)a1 == 0 )
    return 1;
  if ( (unsigned __int8)a1 > 8u )
    return 0;
  switch ( HIBYTE(a1) )
  {
    case 1u:
      return byte_528E4[(unsigned __int8)a1];
    case 2u:
      return byte_528F0[(unsigned __int8)a1];
    case 3u:
      return byte_528FC[(unsigned __int8)a1];
    case 4u:
      return byte_52908[(unsigned __int8)a1];
    default:
      return 0;
  }
}

