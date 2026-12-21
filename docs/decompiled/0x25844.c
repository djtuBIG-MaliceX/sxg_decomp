// sub_25844 @ 0x25844 size 0xb4
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_25844@<eax>(int a1@<eax>, int a2@<ecx>)
{
  int v2; // ebx

  v2 = 1;
  switch ( a1 )
  {
    case '(':
      dword_CE8D4 = a2;
      goto LABEL_14;
    case '-':
      dword_CE8C8 = a2;
      goto LABEL_14;
    case '3':
      dword_CE8D8 = a2;
      goto LABEL_14;
    case '8':
      dword_CE8CC = a2;
      goto LABEL_14;
    case ':':
      dword_CE8D0 = a2;
      goto LABEL_14;
    case ';':
      dword_CE8C4 = a2;
LABEL_14:
      sub_256F8(0x7FFF, (unsigned int *)&dword_CE8DC, &dword_CE8C4);
      LODWORD(qword_CC630) = dword_CE8DC;
      HIDWORD(qword_CC630) = dword_CE8E8;
      LOWORD(qword_CC5D0) = word_CE8E0;
      WORD1(qword_CC5D0) = word_CE8EC;
      WORD2(qword_CC5D0) = word_CE8E4;
      HIWORD(qword_CC5D0) = word_CE8F0;
      return v2;
    default:
      return 0;
  }
}

