// sub_2677A @ 0x2677a size 0x46a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __fastcall sub_2677A(unsigned int a1, int a2, int a3)
{
  int result; // eax

  result = 1;
  switch ( a3 )
  {
    case 109:
      LOWORD(qword_CC590) = a1;
      goto LABEL_4;
    case 110:
      WORD1(qword_CC590) = a1;
LABEL_4:
      HIDWORD(qword_CC590) = 0;
      return result;
    case 111:
      LOWORD(qword_CC5A0) = a1;
      goto LABEL_8;
    case 112:
      qword_CC598 = (unsigned __int16)a1;
      return result;
    case 113:
      WORD1(qword_CC5A0) = a1;
LABEL_8:
      HIDWORD(qword_CC5A0) = 0;
      return result;
    case 114:
      LOWORD(qword_CC5B0) = a1;
      goto LABEL_12;
    case 115:
      qword_CC5A8 = (unsigned __int16)a1;
      return result;
    case 116:
      WORD1(qword_CC5B0) = a1;
LABEL_12:
      HIDWORD(qword_CC5B0) = 0;
      return result;
    case 118:
      qword_CC5B8 = (unsigned __int16)a1;
      return result;
    case 122:
      qword_CC5C0 = (unsigned __int16)a1;
      return result;
    case 125:
      qword_CC5C8 = (unsigned __int16)a1;
      return result;
    case 128:
      qword_CC5D0 = (unsigned __int16)a1;
      return result;
    case 131:
      qword_CC5D8 = (unsigned __int16)a1;
      return result;
    case 135:
      qword_CC5E0 = (unsigned __int16)a1;
      return result;
    case 138:
      qword_CC5E8 = (unsigned __int16)a1;
      return result;
    case 141:
      qword_CC5F0 = (unsigned __int16)a1;
      return result;
    case 144:
      qword_CC5F8 = (unsigned __int16)a1;
      return result;
    case 145:
      qword_CC600 = (unsigned __int16)a1;
      return result;
    case 146:
      qword_CC608 = (unsigned __int16)a1;
      return result;
    case 147:
      qword_CC610 = (unsigned __int16)a1;
      return result;
    case 148:
      qword_CC618 = (unsigned __int16)a1;
      return result;
    case 149:
      unk_CC620 = a1;
      LOWORD(dword_CC626) = 0;
      unk_CC624 = 0;
      unk_CC622 = 0;
      return result;
    case 150:
      HIWORD(dword_CC626) = a1;
      unk_CC62E = 0;
      unk_CC62C = 0;
      unk_CC62A = 0;
      return result;
    case 161:
      qword_CC630 = (unsigned __int16)a1;
      return result;
    case 162:
      LOWORD(qword_CC640) = a1;
      goto LABEL_32;
    case 163:
      qword_CC638 = (unsigned __int16)a1;
      return result;
    case 164:
      WORD1(qword_CC640) = a1;
LABEL_32:
      HIDWORD(qword_CC640) = 0;
      return result;
    case 165:
      WORD1(qword_CC658) = a1;
      goto LABEL_39;
    case 166:
      LOWORD(qword_CC658) = a1;
LABEL_39:
      HIDWORD(qword_CC658) = 0;
      return result;
    case 167:
      WORD1(qword_CC650) = a1;
      goto LABEL_36;
    case 168:
      LOWORD(qword_CC650) = a1;
LABEL_36:
      HIDWORD(qword_CC650) = 0;
      return result;
    case 169:
      qword_CC648 = (unsigned __int16)a1;
      return result;
    case 170:
      LOWORD(qword_CC668) = a1;
      goto LABEL_43;
    case 171:
      qword_CC660 = (unsigned __int16)a1;
      return result;
    case 172:
      WORD1(qword_CC668) = a1;
LABEL_43:
      HIDWORD(qword_CC668) = 0;
      break;
    case 173:
      LOWORD(qword_CC670) = a1;
      break;
    case 176:
      WORD1(qword_CC670) = a1;
      break;
    case 177:
      WORD2(qword_CC670) = a1;
      break;
    case 179:
      HIWORD(qword_CC670) = a1;
      break;
    case 188:
      dword_CC67E = a1;
      unk_CC67C = a1;
      __SET_PAIR__(unk_CC686, unk_CC67A, a1);
      unk_CC684 = HIWORD(a1);
      unk_CC678 = a1;
      unk_CC682 = HIWORD(a1);
      break;
    default:
      result = 0;
      break;
  }
  return result;
}

