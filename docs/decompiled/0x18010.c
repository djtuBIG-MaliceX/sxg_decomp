// sub_18010 @ 0x18010 size 0x139
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_18010@<eax>(unsigned int a1@<ebx>, int a2@<esi>, int a3, unsigned int a4, int a5)
{
  int v5; // eax
  int v6; // edx
  int v7; // eax

  sub_169C2(a2);
  sub_1789E(1);
  *(_DWORD *)((char *)&word_10024 + a2) = 0;
  sub_16644(a2 + 32, 1024);
  sub_16644(a2 + 32800, 1024);
  sub_16631();
  if ( a5 == 0 || (v5 = sub_17FDD(a3, a1, a4)) == -1 )
  {
    sub_208AF(2, 0);
    return sub_16226(a2);
  }
  *(int *)((char *)&dword_6E0C8 + a2) = a3;
  *(int *)((char *)&dword_6E0CC + a2) = a1;
  *(int *)((char *)&dword_6E0D0 + a2) = a4;
  switch ( a3 )
  {
    case 11025:
      v6 = 512;
      goto LABEL_11;
    case 22050:
      v6 = 256;
LABEL_11:
      *(int *)((char *)&dword_6E0E0 + a2) = v6;
      *(int *)((char *)&dword_6E0E4 + a2) = 128;
      goto LABEL_12;
    case 33075:
      *(int *)((char *)&dword_6E0DC + a2) = 170;
      *(int *)((char *)&dword_6E0E0 + a2) = 106;
      *(int *)((char *)&dword_6E0E4 + a2) = 128;
      break;
    case 44100:
      *(int *)((char *)&dword_6E0E0 + a2) = 0;
      v6 = 128;
      *(int *)((char *)&dword_6E0E4 + a2) = 128;
LABEL_12:
      *(int *)((char *)&dword_6E0DC + a2) = v6;
      break;
    default:
      break;
  }
  v7 = 5 * v5;
  *(int *)((char *)&dword_6E0D4 + a2) = dword_5724C[v7];
  *(int *)((char *)&dword_6E0D8 + a2) = dword_57250[v7];
  *(int *)((char *)&dword_6E0E8 + a2) = 4 * a3 / a1;
  *(int *)((char *)&dword_6E0EC + a2) = 4 * a1 / a4;
  sub_208AF(1, a1);
  return sub_16226(a2);
}

