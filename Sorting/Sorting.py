
#Bubble sort

def b_sort(l):
    for i in range(len(l)-1):
        for j in range(0, len(l)-1):
            if l[j]>l[j+1]:
                l[j], l[j+1]=l[j+1], l[j]
    return(l)



#Insertion Sort

def i_sort(l):
    for i in range(1, len(l)):
        for j in range(i, 0, -1):
            if l[j]<l[j-1]:
                l[j], l[j-1]=l[j-1], l[j]
            else: break
    return(l)


#Selection Sort

def s_sort(l):
    for i in range(1, len(l)):
        min=i-1
        for j in range(i, len(l)):
            if l[min]>l[j]:
                min=j
        l[i-1], l[min]=l[min], l[i-1]
    return l


#Merge Sort

# def merge(l1, l2):
#     a=b=0
#     l=[]
#     for i in range(len(l1)+len(l2)):
#         if  b!=len(l2) and a!=len(l1):
#             if l1[a]<l2[b]:
#                 l.append(l1[a])
#                 a+=1
#                 print("a ", a)
#             elif l1[a]>l2[b]:
#                 l.append(l2[b])
#                 b+=1
#                 print("b ", b)
#         elif b==len(l2):
#             l.append(l1[a])
#             a+=1
#         else:
#             l.append(l2[b])
#             b+=1
#     return l

def merge(l, low, high):
    mid=(low+high)//2
    la=[]
    for i in range(low, high+1):
        if i==mid:
            la.append(mid)
            mid+=1
        elif mid==high:
            la.append(i)
        elif l[i]>l[mid]:
            la.append(l[mid])
            mid+=1
        elif l[i]<l[mid]:
            la.append(l[i])
    return la

"""def m_sort(l, i, f):
    mid=(i+f)//2
    m_sort(l, i, mid)
    m_sort(l, mid, f)
"""


l1=[21,4,2]#list(eval(input()))
l2=[15,56,7,89]
#print(s_sort(l))
print(merge(l1,l2))













