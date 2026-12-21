// sub_27253 @ 0x27253 size 0x6ed
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __fastcall sub_27253(int a1, int a2, int a3)
{
  int result; // eax

  result = 1;
  switch ( a3 )
  {
    case 109:
      HIWORD(qword_CC5C0) = a1;
      WORD2(qword_CC5C0) = a1;
      WORD1(qword_CC5C0) = a1;
      LOWORD(qword_CC5C0) = a1;
      return result;
    case 110:
      LOWORD(qword_CC5D0) = a1;
      goto LABEL_20;
    case 111:
      LOWORD(qword_CC5E0) = a1;
      goto LABEL_28;
    case 112:
      HIWORD(qword_CC5C8) = a1;
      WORD2(qword_CC5C8) = a1;
      WORD1(qword_CC5C8) = a1;
      LOWORD(qword_CC5C8) = a1;
      return result;
    case 113:
      unk_CC620 = a1;
      unk_CC622 = 0;
      qword_CC630 = HIWORD(a1);
      return result;
    case 114:
      LODWORD(qword_CC5F0) = (unsigned __int16)a1;
      qword_CC600 = HIWORD(a1);
      return result;
    case 115:
      LODWORD(qword_CC650) = a1;
      return result;
    case 116:
      LOWORD(qword_CC5D8) = a1;
      goto LABEL_24;
    case 117:
      WORD1(qword_CC670) = a1;
      return result;
    case 118:
      LOWORD(qword_CC670) = a1;
      return result;
    case 119:
      LOWORD(qword_CC5B8) = a1;
      *(_DWORD *)((char *)&qword_CC5B8 + 2) = HIWORD(a1);
      HIWORD(qword_CC5B8) = 0;
      return result;
    case 121:
      WORD1(qword_CC5D0) = a1;
      goto LABEL_20;
    case 122:
      WORD1(qword_CC5E0) = a1;
      goto LABEL_28;
    case 123:
      unk_CC624 = a1;
      LOWORD(dword_CC626) = 0;
      qword_CC640 = HIWORD(a1);
      return result;
    case 124:
      HIDWORD(qword_CC5F0) = (unsigned __int16)a1;
      qword_CC610 = HIWORD(a1);
      return result;
    case 125:
      HIDWORD(qword_CC650) = a1;
      return result;
    case 126:
      LOWORD(qword_CC590) = a1;
      return result;
    case 127:
      WORD1(qword_CC590) = a1;
      return result;
    case 128:
      LODWORD(qword_CC598) = (unsigned __int16)a1;
      return result;
    case 131:
      LOWORD(qword_CC660) = a1;
      goto LABEL_44;
    case 132:
      WORD1(qword_CC5D8) = a1;
      goto LABEL_24;
    case 133:
      HIWORD(qword_CC670) = a1;
      return result;
    case 134:
      WORD2(qword_CC670) = a1;
      return result;
    case 136:
      WORD2(qword_CC5D0) = a1;
LABEL_20:
      HIWORD(qword_CC5D0) = 0;
      return result;
    case 137:
      WORD2(qword_CC5E0) = a1;
LABEL_28:
      HIWORD(qword_CC5E0) = 0;
      return result;
    case 138:
      HIWORD(dword_CC626) = a1;
      unk_CC62A = 0;
      qword_CC638 = HIWORD(a1);
      return result;
    case 139:
      LODWORD(qword_CC5F8) = (unsigned __int16)a1;
      qword_CC608 = HIWORD(a1);
      return result;
    case 140:
      LODWORD(qword_CC658) = a1;
      return result;
    case 141:
      WORD2(qword_CC5D8) = a1;
LABEL_24:
      HIWORD(qword_CC5D8) = 0;
      return result;
    case 142:
      LODWORD(qword_CC5E8) = 0;
      HIDWORD(qword_CC5E8) = (unsigned __int16)a1;
      return result;
    case 143:
      unk_CC62C = a1;
      unk_CC62E = 0;
      qword_CC648 = HIWORD(a1);
      return result;
    case 144:
      HIDWORD(qword_CC5F8) = (unsigned __int16)a1;
      qword_CC618 = HIWORD(a1);
      return result;
    case 145:
      HIDWORD(qword_CC658) = a1;
      return result;
    case 148:
      WORD1(qword_CC660) = a1;
LABEL_44:
      HIDWORD(qword_CC660) = 0;
      return result;
    case 149:
      unk_CC678 = a1;
      goto LABEL_53;
    case 150:
      unk_CC67A = a1;
      goto LABEL_53;
    case 152:
      WORD2(qword_CC590) = a1;
      return result;
    case 153:
      HIWORD(qword_CC590) = a1;
      return result;
    case 154:
      HIDWORD(qword_CC598) = (unsigned __int16)a1;
      return result;
    case 155:
      HIWORD(qword_CC5A8) = a1;
      WORD2(qword_CC5A0) = a1;
      return result;
    case 156:
      WORD2(qword_CC5A8) = a1;
      HIWORD(qword_CC5A0) = a1;
      return result;
    case 157:
      HIDWORD(qword_CC5B0) = (unsigned __int16)a1;
      return result;
    case 158:
      WORD2(qword_CC6A0) = a1;
      LOWORD(qword_CC6A0) = a1;
      return result;
    case 159:
      HIWORD(qword_CC6A0) = a1;
      WORD1(qword_CC6A0) = a1;
      return result;
    case 160:
      WORD2(qword_CC690) = a1;
      LOWORD(qword_CC690) = a1;
      return result;
    case 161:
      HIWORD(qword_CC690) = a1;
      WORD1(qword_CC690) = a1;
      return result;
    case 164:
      qword_CC668 = (unsigned __int16)a1;
      return result;
    case 165:
      LOWORD(dword_CC67E) = a1;
LABEL_53:
      unk_CC67C = 0;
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
      HIWORD(qword_CC6D0) = a1;
      WORD2(qword_CC6D0) = a1;
      WORD1(qword_CC6D0) = a1;
      LOWORD(qword_CC6D0) = a1;
      break;
    case 171:
      HIWORD(qword_CC6D8) = a1;
      WORD2(qword_CC6D8) = a1;
      WORD1(qword_CC6D8) = a1;
      LOWORD(qword_CC6D8) = a1;
      break;
    case 172:
      HIWORD(qword_CC6E0) = a1;
      WORD2(qword_CC6E0) = a1;
      WORD1(qword_CC6E0) = a1;
      LOWORD(qword_CC6E0) = a1;
      break;
    case 173:
      HIWORD(qword_CC6B0) = a1;
      WORD2(qword_CC6B0) = a1;
      WORD1(qword_CC6B0) = a1;
      LOWORD(qword_CC6B0) = a1;
      break;
    case 174:
      HIWORD(qword_CC6B8) = a1;
      WORD2(qword_CC6B8) = a1;
      WORD1(qword_CC6B8) = a1;
      LOWORD(qword_CC6B8) = a1;
      break;
    case 175:
      HIWORD(qword_CC6C0) = a1;
      WORD2(qword_CC6C0) = a1;
      WORD1(qword_CC6C0) = a1;
      LOWORD(qword_CC6C0) = a1;
      break;
    case 178:
      HIWORD(qword_CC700) = a1;
      WORD2(qword_CC700) = a1;
      WORD1(qword_CC700) = a1;
      LOWORD(qword_CC700) = a1;
      break;
    case 179:
      HIWORD(qword_CC6F0) = a1;
      WORD2(qword_CC6F0) = a1;
      WORD1(qword_CC6F0) = a1;
      LOWORD(qword_CC6F0) = a1;
      break;
    case 180:
      HIWORD(qword_CC710) = a1;
      WORD2(qword_CC710) = a1;
      WORD1(qword_CC710) = a1;
      LOWORD(qword_CC710) = a1;
      break;
    case 181:
      HIWORD(qword_CC720) = a1;
      WORD2(qword_CC720) = a1;
      WORD1(qword_CC720) = a1;
      LOWORD(qword_CC720) = a1;
      break;
    case 182:
      HIWORD(qword_CC730) = a1;
      WORD2(qword_CC730) = a1;
      WORD1(qword_CC730) = a1;
      LOWORD(qword_CC730) = a1;
      break;
    case 183:
      HIWORD(qword_CC708) = a1;
      WORD2(qword_CC708) = a1;
      WORD1(qword_CC708) = a1;
      LOWORD(qword_CC708) = a1;
      break;
    case 184:
      HIWORD(qword_CC6F8) = a1;
      WORD2(qword_CC6F8) = a1;
      WORD1(qword_CC6F8) = a1;
      LOWORD(qword_CC6F8) = a1;
      break;
    case 185:
      HIWORD(qword_CC718) = a1;
      WORD2(qword_CC718) = a1;
      WORD1(qword_CC718) = a1;
      LOWORD(qword_CC718) = a1;
      break;
    case 186:
      HIWORD(qword_CC728) = a1;
      WORD2(qword_CC728) = a1;
      WORD1(qword_CC728) = a1;
      LOWORD(qword_CC728) = a1;
      break;
    case 187:
      HIWORD(qword_CC738) = a1;
      WORD2(qword_CC738) = a1;
      WORD1(qword_CC738) = a1;
      LOWORD(qword_CC738) = a1;
      break;
    case 188:
      *(_DWORD *)((char *)&qword_CC748 + 2) = 0;
      LOWORD(qword_CC748) = 0;
      HIWORD(qword_CC748) = a1;
      *(_DWORD *)((char *)&qword_CC740 + 2) = 0;
      LOWORD(qword_CC740) = 0;
      HIWORD(qword_CC740) = HIWORD(a1);
      break;
    default:
      result = 0;
      break;
  }
  return result;
}

