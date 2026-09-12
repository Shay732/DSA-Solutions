#TAXI

n=int(input())
g_num=input()
s=list(map(int, g_num.split()))
s=s[:n]
d={1:0, 2:0, 3:0, 4:0}
for i in s:
    d[i]+=1
#print(d,'\n', s)
 
d[1]=abs(d[3]-d[1])
if d[1]<0: d[1]=0
    
#print(d)

if d[2]%2==0: d[2]=d[2]/27
else:
    d[2]=(d[2]//2)+1

    if 1 in d.keys():
        for i in range(2):
            if d[1]>0:
                d[1]-=1

#print(d)           
     
if d[1]%4!=0: d[1]=(d[1]//4)+1
else: d[1]=d[1]//4

#print(d)

taxi=int(sum(d.values()))
print(taxi)