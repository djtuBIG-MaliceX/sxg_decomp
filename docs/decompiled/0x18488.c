// sub_18488 @ 0x18488 size 0x35
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_18488@<eax>(unsigned int a1@<eax>, int a2@<esi>, int a3, unsigned int a4)
{
  if ( sub_17FDD(a3, a1, a4) == -1 )
    return 8;
  sub_3058C();
  sub_18010(a1, a2, a3, a4, 1);
  return 0;
}

