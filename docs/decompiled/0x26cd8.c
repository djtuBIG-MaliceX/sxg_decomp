// sub_26CD8 @ 0x26cd8 size 0x457
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __fastcall sub_26CD8(int a1, int a2)
{
  int result; // eax

  result = 1;
  switch ( a2 )
  {
    case 109:
      WORD2(qword_CC590) = a1;
      LOWORD(qword_CC590) = a1;
      break;
    case 110:
      HIWORD(qword_CC590) = a1;
      WORD1(qword_CC590) = a1;
      break;
    case 111:
      WORD2(qword_CC598) = a1;
      LOWORD(qword_CC598) = a1;
      break;
    case 112:
      HIWORD(qword_CC598) = a1;
      WORD1(qword_CC598) = a1;
      break;
    case 113:
      HIDWORD(qword_CC5A0) = (unsigned __int16)a1;
      LODWORD(qword_CC5A0) = (unsigned __int16)a1;
      break;
    case 114:
      WORD2(qword_CC5A8) = a1;
      LOWORD(qword_CC5A8) = a1;
      break;
    case 115:
      HIWORD(qword_CC5A8) = a1;
      WORD1(qword_CC5A8) = a1;
      break;
    case 116:
      HIDWORD(qword_CC5B0) = (unsigned __int16)a1;
      LODWORD(qword_CC5B0) = (unsigned __int16)a1;
      break;
    case 117:
      HIDWORD(qword_CC5B8) = (unsigned __int16)a1;
      LODWORD(qword_CC5B8) = (unsigned __int16)a1;
      break;
    case 118:
      HIWORD(qword_CC5C0) = a1;
      WORD1(qword_CC5C0) = a1;
      break;
    case 119:
      WORD2(qword_CC5C0) = a1;
      LOWORD(qword_CC5C0) = a1;
      break;
    case 120:
      HIWORD(qword_CC5C8) = a1;
      WORD1(qword_CC5C8) = a1;
      break;
    case 121:
      WORD2(qword_CC5C8) = a1;
      LOWORD(qword_CC5C8) = a1;
      break;
    case 122:
      HIWORD(qword_CC5D0) = a1;
      WORD1(qword_CC5D0) = a1;
      break;
    case 123:
      WORD2(qword_CC5D0) = a1;
      LOWORD(qword_CC5D0) = a1;
      break;
    case 124:
      HIWORD(qword_CC5D8) = a1;
      WORD1(qword_CC5D8) = a1;
      break;
    case 125:
      WORD2(qword_CC5D8) = a1;
      LOWORD(qword_CC5D8) = a1;
      break;
    case 143:
      HIWORD(qword_CC630) = a1;
      WORD2(qword_CC630) = a1;
      WORD1(qword_CC630) = a1;
      LOWORD(qword_CC630) = a1;
      break;
    case 144:
      HIWORD(qword_CC640) = a1;
      WORD2(qword_CC640) = a1;
      WORD1(qword_CC640) = a1;
      LOWORD(qword_CC640) = a1;
      break;
    case 145:
      HIWORD(qword_CC650) = a1;
      WORD2(qword_CC650) = a1;
      WORD1(qword_CC650) = a1;
      LOWORD(qword_CC650) = a1;
      break;
    case 146:
      HIWORD(qword_CC660) = a1;
      WORD2(qword_CC660) = a1;
      WORD1(qword_CC660) = a1;
      LOWORD(qword_CC660) = a1;
      break;
    case 147:
      LOWORD(dword_CC626) = a1;
      unk_CC624 = a1;
      unk_CC622 = a1;
      unk_CC620 = a1;
      break;
    case 156:
      HIWORD(qword_CC638) = a1;
      WORD2(qword_CC638) = a1;
      WORD1(qword_CC638) = a1;
      LOWORD(qword_CC638) = a1;
      break;
    case 157:
      HIWORD(qword_CC648) = a1;
      WORD2(qword_CC648) = a1;
      WORD1(qword_CC648) = a1;
      LOWORD(qword_CC648) = a1;
      break;
    case 158:
      HIWORD(qword_CC658) = a1;
      WORD2(qword_CC658) = a1;
      WORD1(qword_CC658) = a1;
      LOWORD(qword_CC658) = a1;
      break;
    case 159:
      HIWORD(qword_CC668) = a1;
      WORD2(qword_CC668) = a1;
      WORD1(qword_CC668) = a1;
      LOWORD(qword_CC668) = a1;
      break;
    case 160:
      unk_CC62E = a1;
      unk_CC62C = a1;
      unk_CC62A = a1;
      HIWORD(dword_CC626) = a1;
      break;
    case 161:
      unk_CC686 = a1;
      unk_CC682 = a1;
      break;
    case 162:
      unk_CC684 = a1;
      HIWORD(dword_CC67E) = a1;
      break;
    case 163:
      HIWORD(qword_CC688) = a1;
      WORD1(qword_CC688) = a1;
      break;
    case 164:
      WORD2(qword_CC688) = a1;
      LOWORD(qword_CC688) = a1;
      break;
    case 165:
      WORD2(qword_CC5E0) = a1;
      LOWORD(qword_CC5E0) = a1;
      break;
    case 166:
      HIWORD(qword_CC5E0) = a1;
      WORD1(qword_CC5E0) = a1;
      break;
    case 167:
      HIDWORD(qword_CC5E8) = (unsigned __int16)a1;
      LODWORD(qword_CC5E8) = (unsigned __int16)a1;
      break;
    case 168:
      WORD2(qword_CC5F0) = a1;
      LOWORD(qword_CC5F0) = a1;
      break;
    case 169:
      HIWORD(qword_CC5F0) = a1;
      WORD1(qword_CC5F0) = a1;
      break;
    case 170:
      HIDWORD(qword_CC5F8) = (unsigned __int16)a1;
      LODWORD(qword_CC5F8) = (unsigned __int16)a1;
      break;
    case 172:
      HIWORD(qword_CC698) = a1;
      WORD1(qword_CC698) = a1;
      break;
    case 174:
      WORD2(qword_CC698) = a1;
      LOWORD(qword_CC698) = a1;
      break;
    case 175:
      HIWORD(qword_CC670) = a1;
      WORD1(qword_CC670) = a1;
      break;
    case 176:
      WORD2(qword_CC670) = a1;
      LOWORD(qword_CC670) = a1;
      break;
    case 177:
      LOWORD(dword_CC67E) = a1;
      unk_CC67A = a1;
      break;
    case 178:
      unk_CC67C = a1;
      unk_CC678 = a1;
      break;
    case 179:
      WORD2(qword_CC600) = a1;
      LOWORD(qword_CC600) = a1;
      break;
    case 180:
      HIWORD(qword_CC600) = a1;
      WORD1(qword_CC600) = a1;
      break;
    case 181:
      HIDWORD(qword_CC608) = (unsigned __int16)a1;
      LODWORD(qword_CC608) = (unsigned __int16)a1;
      break;
    case 182:
      WORD2(qword_CC610) = a1;
      LOWORD(qword_CC610) = a1;
      break;
    case 183:
      HIWORD(qword_CC610) = a1;
      WORD1(qword_CC610) = a1;
      break;
    case 184:
      HIDWORD(qword_CC618) = (unsigned __int16)a1;
      LODWORD(qword_CC618) = (unsigned __int16)a1;
      break;
    case 185:
      HIWORD(qword_CC690) = a1;
      WORD1(qword_CC690) = a1;
      break;
    case 187:
      WORD2(qword_CC690) = a1;
      LOWORD(qword_CC690) = a1;
      break;
    case 188:
      HIWORD(qword_CC6A0) = a1;
      *(_DWORD *)((char *)&qword_CC6A0 + 2) = 0;
      LOWORD(qword_CC6A0) = 0;
      *(_DWORD *)((char *)&qword_CC6A8 + 2) = 0;
      LOWORD(qword_CC6A8) = 0;
      HIWORD(qword_CC6A8) = HIWORD(a1);
      break;
    default:
      result = 0;
      break;
  }
  return result;
}

