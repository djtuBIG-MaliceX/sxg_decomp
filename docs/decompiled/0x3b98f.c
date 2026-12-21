// sub_3B98F @ 0x3b98f size 0x6d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3B98F(int a1)
{
  int result; // eax

  result = a1;
  switch ( *(_BYTE *)(a1 + 313) )
  {
    case 1:
      *(_DWORD *)(a1 + 284) = sub_3B91D;
      break;
    case 3:
      *(_WORD *)(a1 + 292) = 0;
      *(_DWORD *)(a1 + 284) = sub_3AE73;
      break;
    case 4:
      *(_WORD *)(a1 + 292) = 0;
      *(_DWORD *)(a1 + 284) = sub_3AEED;
      break;
    case 5:
      *(_WORD *)(a1 + 292) = 0;
      *(_DWORD *)(a1 + 284) = sub_3CEC5;
      break;
    default:
      *(_DWORD *)(a1 + 284) = sub_34EBC;
      break;
  }
  return result;
}

