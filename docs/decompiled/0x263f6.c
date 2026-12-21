// sub_263F6 @ 0x263f6 size 0x2c8
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __fastcall sub_263F6(unsigned int a1, int a2, int a3)
{
  int result; // eax

  result = 1;
  switch ( a3 )
  {
    case 117:
      WORD1(qword_CC5C8) = a1;
      break;
    case 119:
      HIWORD(qword_CC5B8) = 0;
      LOWORD(qword_CC5B8) = a1;
      *(_DWORD *)((char *)&qword_CC5B8 + 2) = HIWORD(a1);
      break;
    case 121:
      LODWORD(qword_CC5C0) = (unsigned __int16)a1;
      break;
    case 126:
      LOWORD(qword_CC590) = a1;
      break;
    case 127:
      WORD1(qword_CC590) = a1;
      break;
    case 128:
      LODWORD(qword_CC598) = (unsigned __int16)a1;
      break;
    case 133:
      LOWORD(qword_CC5C8) = a1;
      break;
    case 136:
      HIWORD(qword_CC5C0) = a1;
      WORD2(qword_CC5C0) = a1;
      break;
    case 149:
      HIWORD(qword_CC5C8) = a1;
      WORD2(qword_CC5C8) = a1;
      break;
    case 152:
      WORD2(qword_CC590) = a1;
      break;
    case 153:
      HIWORD(qword_CC590) = a1;
      break;
    case 154:
      HIDWORD(qword_CC598) = (unsigned __int16)a1;
      break;
    case 155:
      HIWORD(qword_CC5A8) = a1;
      WORD2(qword_CC5A0) = a1;
      break;
    case 156:
      WORD2(qword_CC5A8) = a1;
      HIWORD(qword_CC5A0) = a1;
      break;
    case 157:
      HIDWORD(qword_CC5B0) = (unsigned __int16)a1;
      break;
    case 167:
      WORD1(qword_CC5A8) = a1;
      LOWORD(qword_CC5A0) = a1;
      break;
    case 168:
      LOWORD(qword_CC5A8) = a1;
      WORD1(qword_CC5A0) = a1;
      break;
    case 169:
      LODWORD(qword_CC5B0) = (unsigned __int16)a1;
      break;
    case 170:
      HIWORD(qword_CC600) = a1;
      WORD2(qword_CC600) = a1;
      WORD1(qword_CC600) = a1;
      LOWORD(qword_CC600) = a1;
      break;
    case 171:
      HIWORD(qword_CC5F8) = a1;
      WORD2(qword_CC5F8) = a1;
      WORD1(qword_CC5F8) = a1;
      LOWORD(qword_CC5F8) = a1;
      break;
    case 175:
      HIWORD(qword_CC5D8) = a1;
      WORD2(qword_CC5D8) = a1;
      WORD1(qword_CC5D8) = a1;
      LOWORD(qword_CC5D8) = a1;
      break;
    case 178:
      HIWORD(qword_CC608) = a1;
      WORD2(qword_CC608) = a1;
      WORD1(qword_CC608) = a1;
      LOWORD(qword_CC608) = a1;
      break;
    case 180:
      HIWORD(qword_CC610) = a1;
      WORD2(qword_CC610) = a1;
      WORD1(qword_CC610) = a1;
      LOWORD(qword_CC610) = a1;
      break;
    case 181:
      HIWORD(qword_CC618) = a1;
      WORD2(qword_CC618) = a1;
      WORD1(qword_CC618) = a1;
      LOWORD(qword_CC618) = a1;
      break;
    case 184:
      HIWORD(qword_CC5E0) = a1;
      WORD2(qword_CC5E0) = a1;
      WORD1(qword_CC5E0) = a1;
      LOWORD(qword_CC5E0) = a1;
      break;
    case 185:
      HIWORD(qword_CC5E8) = a1;
      WORD2(qword_CC5E8) = a1;
      WORD1(qword_CC5E8) = a1;
      LOWORD(qword_CC5E8) = a1;
      break;
    case 187:
      HIWORD(qword_CC5F0) = a1;
      WORD2(qword_CC5F0) = a1;
      WORD1(qword_CC5F0) = a1;
      LOWORD(qword_CC5F0) = a1;
      break;
    case 188:
      dword_CC626 = a1;
      unk_CC624 = a1;
      __SET_PAIR__(unk_CC62E, unk_CC622, a1);
      unk_CC62C = HIWORD(a1);
      unk_CC620 = a1;
      unk_CC62A = HIWORD(a1);
      break;
    default:
      result = 0;
      break;
  }
  return result;
}

