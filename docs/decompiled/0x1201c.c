// sub_1201C @ 0x1201c size 0xe4
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_1201C(struct _KMUTANT *this, int ***a2, PRKMUTEX Mutex, _DWORD *a4)
{
  struct _LIST_ENTRY *Flink; // ecx
  int result; // eax
  LIST_ENTRY *p_MutantListEntry; // ebx
  unsigned int **v8; // edi
  LIST_ENTRY *v9; // eax
  int v10; // eax
  int v12; // [esp+Ch] [ebp-4h]
  struct _LIST_ENTRY *Mutexa; // [esp+1Ch] [ebp+Ch]

  Flink = Mutex->Header.WaitListHead.Flink;
  result = -2005397203;
  v12 = -2005397203;
  p_MutantListEntry = &Mutex->MutantListEntry;
  if ( Flink == nullptr )
    return result;
  v8 = (unsigned int **)sub_12230(4 * (_DWORD)Flink);
  if ( v8 == nullptr )
    return -2147024882;
  Mutexa = nullptr;
  if ( Mutex->Header.WaitListHead.Flink == nullptr )
  {
LABEL_7:
    if ( Mutex->Header.LockNV == 1 )
    {
      *a4 = 1;
      v12 = sub_11DE0((int)this, a2, Mutex, (int)v8, *v8, 0);
    }
    if ( Mutex->Header.LockNV == 3 )
    {
      *a4 = 1;
      v10 = sub_11DE0((int)this, a2, Mutex, (int)v8, *v8, 1);
    }
    else
    {
      if ( Mutex->Header.LockNV != 2 )
      {
LABEL_15:
        ExFreePool(v8);
        return v12;
      }
      *a4 = 0;
      v10 = sub_11A6A(this, a2, (int)Mutex, (int)v8, (int)*v8);
    }
    v12 = v10;
    goto LABEL_15;
  }
  v9 = p_MutantListEntry;
  while ( v9->Flink < Mutex->Header.WaitListHead.Blink )
  {
    Mutexa = (struct _LIST_ENTRY *)((char *)Mutexa + 1);
    *(struct _LIST_ENTRY **)((char *)&v9->Flink + (char *)v8 - (char *)p_MutantListEntry) = (struct _LIST_ENTRY *)((char *)Mutex + (unsigned int)v9->Flink);
    v9 = (LIST_ENTRY *)((char *)v9 + 4);
    if ( Mutexa >= Mutex->Header.WaitListHead.Flink )
      goto LABEL_7;
  }
  ExFreePool(v8);
  return -2005397204;
}

