// sub_303BB @ 0x303bb size 0x57
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_303BB@<eax>(int a1@<esi>)
{
  int v1; // ebx
  __int16 v3; // di
  char *i; // edx

  v1 = *(_DWORD *)(a1 + 4);
  if ( (unsigned int)(unsigned __int16)word_EB4B8 + v1 + 3 > 0x2800 )
    return 67;
  v3 = sub_302DA();
  sub_30307(2);
  sub_30307(SBYTE1(v1));
  sub_30307(v1);
  for ( i = *(char **)a1; v1 != 0; --v1 )
    sub_30307(*i);
  sub_302F2(v3);
  return 0;
}

