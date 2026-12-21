// sub_36129 @ 0x36129 size 0x24
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __userpurge sub_36129@<al>(int a1@<eax>, int a2@<esi>, char a3, unsigned __int8 a4)
{
  if ( a4 < 0x40u && *(_BYTE *)(a1 + 51) < *(_BYTE *)(a1 + 50) )
    a4 = 64;
  LOBYTE(a1) = a3;
  return sub_35F12(a1, a2, a4);
}

