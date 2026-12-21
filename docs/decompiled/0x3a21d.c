// sub_3A21D @ 0x3a21d size 0x46
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_3A21D@<eax>(int a1@<ebx>, _BYTE *a2@<edi>, _BYTE *a3@<esi>, unsigned __int8 *a4)
{
  int v4; // edx
  int v5; // ecx
  char v6; // al

  sub_3A1B4(a3, a2);
  a3[125] = *(_BYTE *)(a1 + 221);
  a3[126] = *a2;
  v6 = a2[3];
  a3[132] = 0;
  a3[127] = v6;
  if ( (*(_BYTE *)(a1 + 218) & 2) != 0 )
    a3[135] = 1;
  sub_37AD2(v5, v4, (int)a3, a4, (int)a2);
  return sub_39560((int)a3);
}

