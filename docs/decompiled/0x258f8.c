// sub_258F8 @ 0x258f8 size 0xb4
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_258F8@<eax>(int a1@<eax>, int a2@<ecx>)
{
  int v2; // ebx

  v2 = 1;
  switch ( a1 )
  {
    case '(':
      dword_CE904 = a2;
      goto LABEL_14;
    case '-':
      dword_CE8F8 = a2;
      goto LABEL_14;
    case '3':
      dword_CE908 = a2;
      goto LABEL_14;
    case '8':
      dword_CE8FC = a2;
      goto LABEL_14;
    case ':':
      dword_CE900 = a2;
      goto LABEL_14;
    case ';':
      dword_CE8F4 = a2;
LABEL_14:
      sub_256F8(0x7FFF, (unsigned int *)&dword_CE90C, &dword_CE8F4);
      dword_CC6C8 = dword_CE90C;
      dword_CC6E8 = dword_CE918;
      LOWORD(qword_CC680) = word_CE91C;
      WORD1(qword_CC680) = word_CE910;
      WORD2(qword_CC680) = word_CE920;
      HIWORD(qword_CC680) = word_CE914;
      return v2;
    default:
      return 0;
  }
}

