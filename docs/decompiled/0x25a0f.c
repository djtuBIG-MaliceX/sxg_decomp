// sub_25A0F @ 0x25a0f size 0x15d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_25A0F@<eax>(unsigned __int16 a1@<cx>, unsigned int a2@<esi>)
{
  int result; // eax

  result = 1;
  if ( a2 > 0xBE )
    return 0;
  switch ( a2 )
  {
    case 1u:
      HIDWORD(qword_CC378) = a1;
      break;
    case 2u:
      WORD2(qword_CC3A0) = a1;
      LOWORD(qword_CC3A0) = a1;
      break;
    case 3u:
      WORD2(qword_CC3A8) = a1;
      LOWORD(qword_CC3A8) = a1;
      break;
    case 4u:
      WORD2(qword_CC398) = a1;
      LOWORD(qword_CC398) = a1;
      break;
    case 5u:
      HIWORD(qword_CC3A0) = a1;
      WORD1(qword_CC3A0) = a1;
      break;
    case 6u:
      HIWORD(qword_CC3A8) = a1;
      WORD1(qword_CC3A8) = a1;
      break;
    case 7u:
      HIWORD(qword_CC398) = a1;
      WORD1(qword_CC398) = a1;
      break;
    case 0xDu:
      HIDWORD(qword_CC3B0) = a1;
      break;
    case 0xEu:
      HIWORD(qword_CC3B8) = a1;
      WORD1(qword_CC3B8) = a1;
      break;
    case 0xFu:
      HIWORD(qword_CC3C0) = a1;
      WORD1(qword_CC3C0) = a1;
      break;
    case 0x11u:
      HIDWORD(qword_CC380) = a1;
      LODWORD(qword_CC380) = a1;
      break;
    case 0x12u:
      WORD2(qword_CC388) = a1;
      LOWORD(qword_CC388) = a1;
      break;
    case 0x13u:
      HIWORD(qword_CC388) = a1;
      WORD1(qword_CC388) = a1;
      break;
    case 0x14u:
      WORD2(qword_CC390) = a1;
      LOWORD(qword_CC390) = a1;
      break;
    case 0x15u:
      HIWORD(qword_CC390) = a1;
      WORD1(qword_CC390) = a1;
      break;
    case 0x16u:
      LODWORD(qword_CC3B0) = a1;
      break;
    case 0x17u:
      WORD2(qword_CC3B8) = a1;
      LOWORD(qword_CC3B8) = a1;
      break;
    case 0x18u:
      WORD2(qword_CC3C0) = a1;
      LOWORD(qword_CC3C0) = a1;
      break;
    case 0xBEu:
      LODWORD(qword_CC378) = a1;
      break;
    default:
      return 0;
  }
  return result;
}

