// sub_15BD3 @ 0x15bd3 size 0x8c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_15BD3@<eax>(int a1@<esi>, int *a2)
{
  if ( (byte_5738C & 0xEF) != 0 )
  {
    sub_15B50((int)a2, 14, (char *)0x1A, a2[2]);
    sub_15B50((int)a2, 14, (char *)0x1B, a2[3]);
    sub_15B50((int)a2, 14, (char *)0x1C, a2[4]);
    sub_15B50((int)a2, 4, (char *)5, a2[5]);
    return sub_15B50((int)a2, 17, (char *)0x30, a2[6]);
  }
  else
  {
    sub_15B50(a1, 14, (char *)0x1A, 1);
    sub_15B50(a1, 14, (char *)0x1B, 0);
    sub_15B50(a1, 14, (char *)0x1C, 0);
    sub_15B50(a1, 4, (char *)5, a2[5]);
    return sub_15B50(a1, 17, (char *)0x30, 32);
  }
}

