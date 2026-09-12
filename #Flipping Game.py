#Flipping Game

n=int(input())
g_num=input()
s=list(map(int, g_num.split()))
s=s[:n]

p=[]  #List containing lists containing indices of clusters of 0s
c=[]  #List containing indices of one such cluster

print(s) 

for i in range(n):
    if s[i]==0:
        c.append(i)
        #print(i)
        if i==n-1:
            if len(c)!=0: p.append(c)
    else:
        if len(c)!=0: p.append(c)
        c=[]

#Indices to be flipped will initially be the indices of first and last element of the largest list in p
#flip=max(p, key=len)
#print(flip)

#Right side extension
pind=0 #p.index(flip) #index of the rightmost element of the rightmost list(to be flipped) in p

#ind=flip[-1]   #Overall index in s
'''while 1:
    if p[-1]==flip: break
    else: '''
right=pind     #rightmost index(in p) to be checked
#left=pind-1
zeroes=0

if len(p)!=0:
    i=p[0][0] if p[0][0]>1 else 1
    j=p[pind][-1]
    while right<len(p)-1:
        right+=1                                  #Run until right is the rightmost index of p
        num1=(p[right][0]-p[pind][-1]-1)-zeroes             #Number of 1s in between the end of index and the start of right
        num0=len(p[right])+zeroes      
        #print('1: ', num1, "0: ", num0)
        if num0>=num1:
            j=p[right][-1]
        zeroes+=len(p[right])
        right+=1
        #if : break
        #pind+=1
    
    #print('j: ', j)
    #print('i: ', i)
    #print(p)

    for k in range(i, j+1):
        print(s[k])
        s[k]=1-s[k]

print(s)
print(s.count(1))