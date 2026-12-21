// sub_2578E @ 0x2578e size 0xb6
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_2578E@<eax>(int a1@<eax>, int a2@<ecx>)
{
  int v2; // ebx

  v2 = 1;
  switch ( a1 )
  {
    case 9:
      dword_CE8A4 = a2;
      goto LABEL_14;
    case 14:
      dword_CE898 = a2;
      goto LABEL_14;
    case 19:
      dword_CE8A8 = a2;
      goto LABEL_14;
    case 22:
      dword_CE894 = a2;
      goto LABEL_14;
    case 25:
      dword_CE89C = a2;
      goto LABEL_14;
    case 27:
      dword_CE8A0 = a2;
LABEL_14:
      sub_256F8(0x1FFF, (unsigned int *)&dword_CE8AC, &dword_CE894);
      dword_CC588 = dword_CE8AC;
      dword_CC58C = dword_CE8B8;
      LOWORD(qword_CC528) = word_CE8B0;
      WORD1(qword_CC528) = word_CE8BC;
      WORD2(qword_CC528) = word_CE8B4;
      HIWORD(qword_CC528) = word_CE8C0;
      return v2;
    default:
      return 0;
  }
}

