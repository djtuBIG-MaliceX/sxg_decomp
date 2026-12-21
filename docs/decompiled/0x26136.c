// sub_26136 @ 0x26136 size 0x2c0
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_26136@<eax>(unsigned int a1@<eax>, unsigned int a2@<ecx>)
{
  int result; // eax

  result = 1;
  switch ( a1 )
  {
    case 9u:
      qword_CC510 = a2;
      return result;
    case 0x1Au:
      WORD1(qword_CC520) = a2;
      return result;
    case 0x25u:
      LODWORD(qword_CC518) = (unsigned __int16)a2;
      return result;
    case 0x28u:
      LOWORD(qword_CC520) = a2;
      return result;
    case 0x34u:
      HIWORD(qword_CC518) = a2;
      WORD2(qword_CC518) = a2;
      return result;
    case 0x37u:
      HIWORD(qword_CC520) = a2;
      WORD2(qword_CC520) = a2;
      return result;
    case 0x3Cu:
      WORD2(qword_CC4E8) = a2;
      return result;
    case 0x3Du:
      HIWORD(qword_CC4E8) = a2;
      return result;
    case 0x3Eu:
      HIDWORD(qword_CC4F0) = (unsigned __int16)a2;
      return result;
    case 0x3Fu:
      HIWORD(qword_CC500) = a2;
      WORD2(qword_CC4F8) = a2;
      return result;
    case 0x40u:
      WORD2(qword_CC500) = a2;
      HIWORD(qword_CC4F8) = a2;
      return result;
    case 0x41u:
      HIDWORD(qword_CC508) = (unsigned __int16)a2;
      return result;
    case 0x42u:
      HIWORD(qword_CC530) = a2;
      WORD2(qword_CC530) = a2;
      WORD1(qword_CC530) = a2;
      LOWORD(qword_CC530) = a2;
      return result;
    case 0x49u:
      LOWORD(qword_CC4E8) = a2;
      return result;
    case 0x4Au:
      WORD1(qword_CC4E8) = a2;
      return result;
    case 0x4Bu:
      LODWORD(qword_CC4F0) = (unsigned __int16)a2;
      return result;
    case 0x4Cu:
      WORD1(qword_CC500) = a2;
      LOWORD(qword_CC4F8) = a2;
      return result;
    case 0x4Du:
      LOWORD(qword_CC500) = a2;
      WORD1(qword_CC4F8) = a2;
      return result;
    case 0x4Eu:
      LODWORD(qword_CC508) = (unsigned __int16)a2;
      return result;
    case 0x4Fu:
      HIWORD(qword_CC550) = a2;
      WORD2(qword_CC550) = a2;
      WORD1(qword_CC550) = a2;
      LOWORD(qword_CC550) = a2;
      return result;
    case 0x50u:
      HIWORD(qword_CC558) = a2;
      WORD2(qword_CC558) = a2;
      WORD1(qword_CC558) = a2;
      LOWORD(qword_CC558) = a2;
      return result;
    case 0x57u:
      *(_DWORD *)((char *)&qword_CC578 + 2) = 0;
      LOWORD(qword_CC578) = 0;
      *(_DWORD *)((char *)&qword_CC580 + 2) = 0;
      LOWORD(qword_CC580) = 0;
      HIWORD(qword_CC580) = HIWORD(a2);
      HIWORD(qword_CC578) = a2;
      break;
    case 0x60u:
      HIWORD(qword_CC568) = a2;
      WORD2(qword_CC568) = a2;
      WORD1(qword_CC568) = a2;
      LOWORD(qword_CC568) = a2;
      break;
    case 0x61u:
      HIWORD(qword_CC570) = a2;
      WORD2(qword_CC570) = a2;
      WORD1(qword_CC570) = a2;
      LOWORD(qword_CC570) = a2;
      break;
    case 0x69u:
      HIWORD(qword_CC540) = a2;
      WORD2(qword_CC540) = a2;
      WORD1(qword_CC540) = a2;
      LOWORD(qword_CC540) = a2;
      break;
    case 0x6Au:
      HIWORD(qword_CC548) = a2;
      WORD2(qword_CC548) = a2;
      WORD1(qword_CC548) = a2;
      LOWORD(qword_CC548) = a2;
      break;
    default:
      return 0;
  }
  return result;
}

