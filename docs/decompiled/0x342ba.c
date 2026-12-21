// sub_342BA @ 0x342ba size 0x65
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_342BA(int a1, unsigned __int8 a2, char a3)
{
  byte_CF1DF = 0;
  switch ( a2 )
  {
    case '@':
      sub_3ABF0(a3, a1);
      break;
    case 'B':
      sub_3ACEE(a3, a1);
      break;
    case 'T':
      sub_36BEE(a1);
      break;
    case 'x':
      sub_33635(a3, a1);
      break;
    default:
      if ( a2 > 0x7Au && a2 <= 0x7Du )
        sub_335B8(a3, a1);
      break;
  }
}

