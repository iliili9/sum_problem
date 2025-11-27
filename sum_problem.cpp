#include <iostream>
#include <cmath>
using namespace std;

int main() {
	int N, Q;
	cin>>N; //number of elements
	cin>>Q; //number of queries
	int *p=new int [N/2 +2]; //possible solutions
	long long *g=new long long [N];//input array
	long long *sum=new long long [N];//sum[i]=g[0]+...+g[i]
	cin>>g[0];
	sum[0]=g[0];
	p[0]=0;
	int j=1; //number of possible solutions
	int *h=new int [N]; //mapping g->p
	h[0]=0;
	for (int i=1; i<N; i++) {
		cin>>g[i];
		sum[i]=sum[i-1]+g[i];
		h[i]=h[i-1];
		if (g[i-1]<0 and g[i]>=0) {
			h[i]=j;
			p[j++]=i;
		}
	}
	int *startt=new int [Q]; //0-indexed
	int *endd=new int [Q]; //0-indexed
	for (int i=0; i<Q; i++) {
		cin>>startt[i];
		cin>>endd[i];
	}
	long long *result= new long long [Q];
	int minn;	
	if (j>1) {
		int m=0;
		int ii=0;
		int pppppp=1;
		int bbb=(int)(log2(j)/2);
		if (bbb==0)
				bbb=1;
		int aaa=(int) ceil(j/bbb);
		aaa++;
		long long *A=new long long [aaa];
		int *B=new int [aaa];
		A[m++]=0;
		B[0]=p[0];
		for (int i=1; i<j; i++) {
			if (m>=bbb) {
				m=1;
				B[++ii]=p[i];
				A[ii]=sum[p[i]-1];
				pppppp++;
			}
			else {
				if (A[ii]>sum[p[i]-1]) {
					A[ii]=sum[p[i]-1];
					B[ii]=p[i];
				}
				m++;
			}
		}		
		int kkk=(int)ceil(log2(pppppp))+1;
		int **stt=new int*[kkk];
		for (int k=0; k<kkk; k++) {
			stt[k]=new int[pppppp];}
		for (int i=0; i<pppppp; i++) {
			stt[0][i]=i;
		}
		for (int k=1; k<kkk; k++) {
			int lllll=1<<k;
			for (int i=0; i+lllll<=pppppp; i++) {
				int left=stt[k-1][i];
				int right=stt[k-1][i+(lllll/2)];
				if (A[left]<A[right])
					stt[k][i]=left;
				else
					stt[k][i]=right;
			}
		}
		for (int i=0; i<Q; i++) {
			int start=startt[i];
			long long hst;
			if (start<=0) {
				start=0;
				hst=0;
			}
			else
				hst=sum[start-1];
			long long hen;
			int end=endd[i];
			if (end>=N)
				end=N-1;
			if (end<=0) {
				end=0;
				hen=0;
			}
			else 
				hen=sum[end-1];
			if (hst<=hen)
				minn=start;
			else 
				minn=end;
			int st=h[start];
			if (p[st]<start)
				st++;
			int en=h[end];
			int f=st/bbb;
			int l=en/bbb;
			if (st%bbb!=0)
				f+=1;
			if ((en+1)%bbb!=0 or bbb==1)
				l--;
			if (f<=l and f<pppppp) {
				int hhhhh=l-f+1;
				int hhhh=(int)log2(hhhhh);
				int left=stt[hhhh][f];
				int ggg=l-(1<<hhhh)+1;
				if (ggg>pppppp-1)
					ggg=pppppp-1;
				int right=stt[hhhh][l-(1<<hhhh)+1];
				int aa=0;
				if (A[left]<A[right])
					aa=left;
				else
					aa=right;
				if (B[aa]>start and B[aa]<=end) {
					if (minn!=0 and sum[minn-1]>sum[B[aa]-1])
						minn=B[aa];
					else if (minn==0 and sum[B[aa]-1]<0)
						minn=B[aa];
				}
			}
			int first_unchecked=f*bbb;
			if (first_unchecked>en)
				first_unchecked=en;
			for (int jj=st; jj<=first_unchecked and jj<j;jj++) {
				if (p[jj]>0) {
					if (minn!=0 and sum[minn-1]>sum[p[jj]-1])
						minn=p[jj];
					else if (minn==0 and sum[p[jj]-1]<0)
						minn=p[jj];
				}
			}
			int last_unchecked=(l+1)*bbb;
			if (last_unchecked<st)
				last_unchecked=st;		
			for (int jj=last_unchecked; jj<=en and jj<j;jj++) {
				if (p[jj]>0) {
					if (minn!=0 and sum[minn-1]>sum[p[jj]-1])
						minn=p[jj];
					else if (minn==0 and sum[p[jj]-1]<0)
						minn=p[jj];
				}
			}	
			if (minn==0) {
				result[i]=sum[end];
			}
			else {
				result[i]=sum[end]-sum[minn-1];
			}
		}
		delete []A;
		delete []B;
		for (int k=0; k<kkk; k++)
			delete [] stt[k];
		delete [] stt;
	}
	else {
		for (int i=0; i<Q; i++) {
			int start=startt[i];
			long long hst;
			if (start<=0) {
				start=0;
				hst=0;
			}
			else
				hst=sum[start-1];
			long long hen;
			int end=endd[i];
			if (end>=N)
				end=N-1;
			if (end<0) {
				end=0;
				hen=0;
			}
			else 
				hen=sum[end-1];
			if (hst<=hen)
				minn=start;
			else 
				minn=end;
			if (minn==0)
				result[i]=sum[end];
			else
				result[i]=sum[end]-sum[minn-1];
		}
	}
	for (int i=0; i<Q; i++)
		cout<<result[i]<<endl;
	delete []startt;
	delete []endd;
	delete []g;
	delete []sum;
	delete []p;
	delete []h;
	delete []result;
	return 0;
}
		