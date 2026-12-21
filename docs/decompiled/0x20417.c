// sub_20417 @ 0x20417 size 0x7d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_20417@<eax>(int result@<eax>)
{
  switch ( result )
  {
    case 11025:
      byte_CBB90 = 2;
      break;
    case 22050:
      byte_CBB90 = 1;
      break;
    case 33075:
      byte_CBB90 = 3;
      break;
    case 44100:
      byte_CBB90 = 0;
      break;
    default:
      return result;
  }
  sub_1966D(0, COERCE_FLOAT(254), 0xFFFF);
  sub_1F363(0);
  sub_1966D(1, COERCE_FLOAT(254), 0xFFFF);
  sub_1F363(1);
  sub_1966D(2, COERCE_FLOAT(254), 0xFFFF);
  return sub_1F363(2);
}

