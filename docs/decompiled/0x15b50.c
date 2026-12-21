// sub_15B50 @ 0x15b50 size 0x83
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_15B50@<eax>(int a1@<esi>, int a2, char *SourceString, int a4)
{
  _BYTE v5[36]; // [esp+0h] [ebp-24h] BYREF

  switch ( a2 )
  {
    case 24:
      return sub_15914(1);
    case 25:
      dword_57378 = 0;
      return 1;
    case 34:
      return sub_15447(SourceString);
    case 35:
      sub_15393(a1, SourceString, a4);
      return 0;
    case 37:
      sub_15469(v5);
      sub_15BD3(v5);
      return 0;
    case 38:
      return sub_15AA7(SourceString) == 0;
    default:
      return sub_15EE8(a2, SourceString, a4);
  }
}

