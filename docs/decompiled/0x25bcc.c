// sub_25BCC @ 0x25bcc size 0x4f6
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __fastcall sub_25BCC(int a1, unsigned int a2)
{
  int result; // eax

  result = 1;
  if ( a2 > 0x3B )
  {
    if ( a2 <= 0x5D )
    {
      switch ( a2 )
      {
        case 'E':
          HIWORD(qword_CC4A8) = a1;
          WORD1(qword_CC4A8) = a1;
          return result;
        case 'F':
          WORD2(qword_CC4A8) = a1;
          LOWORD(qword_CC4A8) = a1;
          return result;
        case 'G':
          HIWORD(qword_CC4B0) = a1;
          WORD1(qword_CC4B0) = a1;
          return result;
        case 'H':
          WORD2(qword_CC4B0) = a1;
          LOWORD(qword_CC4B0) = a1;
          return result;
        case 'Q':
          HIWORD(qword_CC4B8) = a1;
          WORD1(qword_CC4B8) = a1;
          return result;
        case 'R':
          WORD2(qword_CC4B8) = a1;
          LOWORD(qword_CC4B8) = a1;
          return result;
        case 'S':
          HIWORD(qword_CC4C0) = a1;
          WORD1(qword_CC4C0) = a1;
          return result;
        case 'T':
          WORD2(qword_CC4C0) = a1;
          LOWORD(qword_CC4C0) = a1;
          return result;
        case 'Y':
          WORD2(qword_CC418) = a1;
          LOWORD(qword_CC418) = a1;
          return result;
        case 'Z':
          HIWORD(qword_CC418) = a1;
          WORD1(qword_CC418) = a1;
          return result;
        case '[':
          HIDWORD(qword_CC420) = (unsigned __int16)a1;
          LODWORD(qword_CC420) = (unsigned __int16)a1;
          return result;
        case '\\':
          WORD2(qword_CC428) = a1;
          LOWORD(qword_CC428) = a1;
          return result;
        case ']':
          HIWORD(qword_CC428) = a1;
          WORD1(qword_CC428) = a1;
          return result;
        default:
          return 0;
      }
    }
    switch ( a2 )
    {
      case '^':
        HIDWORD(qword_CC430) = (unsigned __int16)a1;
        LODWORD(qword_CC430) = (unsigned __int16)a1;
        break;
      case '_':
        word_CC4CE = a1;
        word_CC4CA = a1;
        break;
      case 'a':
        word_CC4CC = a1;
        word_CC4C8 = a1;
        break;
      case 'b':
        WORD2(qword_CC438) = a1;
        LOWORD(qword_CC438) = a1;
        break;
      case 'c':
        HIWORD(qword_CC438) = a1;
        WORD1(qword_CC438) = a1;
        break;
      case 'd':
        HIDWORD(qword_CC440) = (unsigned __int16)a1;
        LODWORD(qword_CC440) = (unsigned __int16)a1;
        break;
      case 'e':
        WORD2(qword_CC448) = a1;
        LOWORD(qword_CC448) = a1;
        break;
      case 'f':
        HIWORD(qword_CC448) = a1;
        WORD1(qword_CC448) = a1;
        break;
      case 'g':
        HIDWORD(qword_CC450) = (unsigned __int16)a1;
        LODWORD(qword_CC450) = (unsigned __int16)a1;
        break;
      case 'h':
        word_CC4D6 = a1;
        word_CC4D2 = a1;
        break;
      case 'j':
        word_CC4D4 = a1;
        word_CC4D0 = a1;
        break;
      default:
        return 0;
    }
  }
  else
  {
    if ( a2 == 59 )
    {
      WORD2(qword_CC410) = a1;
      LOWORD(qword_CC410) = a1;
      return result;
    }
    if ( a2 <= 0x2A )
    {
      switch ( a2 )
      {
        case 0xBu:
          HIWORD(qword_CC4D8) = a1;
          *(_DWORD *)((char *)&qword_CC4D8 + 2) = 0;
          LOWORD(qword_CC4D8) = 0;
          *(_DWORD *)((char *)&qword_CC4E0 + 2) = 0;
          LOWORD(qword_CC4E0) = 0;
          HIWORD(qword_CC4E0) = HIWORD(a1);
          return result;
        case 0x1Bu:
          HIWORD(qword_CC458) = a1;
          WORD2(qword_CC458) = a1;
          WORD1(qword_CC458) = a1;
          LOWORD(qword_CC458) = a1;
          return result;
        case 0x1Cu:
          HIWORD(qword_CC468) = a1;
          WORD2(qword_CC468) = a1;
          WORD1(qword_CC468) = a1;
          LOWORD(qword_CC468) = a1;
          return result;
        case 0x1Du:
          HIWORD(qword_CC478) = a1;
          WORD2(qword_CC478) = a1;
          WORD1(qword_CC478) = a1;
          LOWORD(qword_CC478) = a1;
          return result;
        case 0x1Eu:
          HIWORD(qword_CC488) = a1;
          WORD2(qword_CC488) = a1;
          WORD1(qword_CC488) = a1;
          LOWORD(qword_CC488) = a1;
          return result;
        case 0x1Fu:
          HIWORD(qword_CC498) = a1;
          WORD2(qword_CC498) = a1;
          WORD1(qword_CC498) = a1;
          LOWORD(qword_CC498) = a1;
          return result;
        case 0x20u:
          HIWORD(qword_CC460) = a1;
          WORD2(qword_CC460) = a1;
          WORD1(qword_CC460) = a1;
          LOWORD(qword_CC460) = a1;
          return result;
        case 0x21u:
          HIWORD(qword_CC470) = a1;
          WORD2(qword_CC470) = a1;
          WORD1(qword_CC470) = a1;
          LOWORD(qword_CC470) = a1;
          return result;
        case 0x22u:
          HIWORD(qword_CC480) = a1;
          WORD2(qword_CC480) = a1;
          WORD1(qword_CC480) = a1;
          LOWORD(qword_CC480) = a1;
          return result;
        case 0x23u:
          HIWORD(qword_CC490) = a1;
          WORD2(qword_CC490) = a1;
          WORD1(qword_CC490) = a1;
          LOWORD(qword_CC490) = a1;
          return result;
        case 0x24u:
          HIWORD(qword_CC4A0) = a1;
          WORD2(qword_CC4A0) = a1;
          WORD1(qword_CC4A0) = a1;
          LOWORD(qword_CC4A0) = a1;
          return result;
        case 0x29u:
          HIWORD(qword_CC3F8) = a1;
          WORD1(qword_CC3F8) = a1;
          return result;
        case 0x2Au:
          WORD2(qword_CC3F8) = a1;
          LOWORD(qword_CC3F8) = a1;
          return result;
        default:
          return 0;
      }
    }
    switch ( a2 )
    {
      case '+':
        HIWORD(qword_CC400) = a1;
        WORD1(qword_CC400) = a1;
        break;
      case ',':
        WORD2(qword_CC400) = a1;
        LOWORD(qword_CC400) = a1;
        break;
      case '-':
        WORD2(qword_CC3D0) = a1;
        LOWORD(qword_CC3D0) = a1;
        break;
      case '.':
        HIWORD(qword_CC3D0) = a1;
        WORD1(qword_CC3D0) = a1;
        break;
      case '/':
        HIDWORD(qword_CC3D8) = (unsigned __int16)a1;
        LODWORD(qword_CC3D8) = (unsigned __int16)a1;
        break;
      case '0':
        WORD2(qword_CC3E0) = a1;
        LOWORD(qword_CC3E0) = a1;
        break;
      case '1':
        HIWORD(qword_CC3E0) = a1;
        WORD1(qword_CC3E0) = a1;
        break;
      case '2':
        HIDWORD(qword_CC3E8) = (unsigned __int16)a1;
        LODWORD(qword_CC3E8) = (unsigned __int16)a1;
        break;
      case '3':
        HIDWORD(qword_CC3F0) = (unsigned __int16)a1;
        LODWORD(qword_CC3F0) = (unsigned __int16)a1;
        break;
      case '8':
        HIWORD(qword_CC408) = a1;
        WORD1(qword_CC408) = a1;
        break;
      case '9':
        WORD2(qword_CC408) = a1;
        LOWORD(qword_CC408) = a1;
        break;
      case ':':
        HIWORD(qword_CC410) = a1;
        WORD1(qword_CC410) = a1;
        break;
      default:
        return 0;
    }
  }
  return result;
}

