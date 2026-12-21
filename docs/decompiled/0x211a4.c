// sub_211A4 @ 0x211a4 size 0x55
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_211A4(unsigned __int8 a1)
{
  int result; // eax
  __int64 *v2; // edi
  int v3; // [esp-4h] [ebp-8h]

  switch ( a1 )
  {
    case 0u:
      v3 = 14;
      v2 = &qword_CC750;
      goto LABEL_10;
    case 1u:
      v3 = 6;
      v2 = &qword_CC788;
      goto LABEL_10;
    case 2u:
LABEL_7:
      v3 = 30;
      v2 = &qword_CC7A0;
LABEL_10:
      memset(v2, 0, 4 * v3);
      return 0;
    default:
      break;
  }
  if ( a1 == 15 || (result = a1 - 255, a1 == 255) )
  {
    memset(&qword_CC750, 0, 0x38u);
    memset(&qword_CC788, 0, 0x18u);
    goto LABEL_7;
  }
  return result;
}

