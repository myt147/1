#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct contact{
    char name[20];
    char phone[20];
    char email[30];
    struct contact *next;
}Contact;
//const 关键字-一旦赋值不能重新赋值，只读不改，一般拿来放提示文字
//printf打印到屏幕sprintf 打印到字符串数组但不安全，snprintf安全版的sprintf
//将用户输入存入buffer,prompt是安全输入提示语
//fgets会自动预留一位给字符串结束符，所以实际最多可读max_len-1 个字符
int input_string(const char *prompt,char *buffer,int max_len){
    while(1){
        printf("%s: ",prompt);
       if(fgets(buffer,max_len,stdin)==NULL){
        return 0;
       }
       //去掉末尾换行符-模板
       //正常输入且字符没超限的话会读取末尾\n
       //因此当没读取到\n就代表输入过长超出缓冲区，致使读满后截断
       //strlen--统计字符串有效字符个数，不计末尾\0
       //size_t是strlen的无符号类型返回值，这里在进行强制类型转换避免符号不匹配
       buffer[strcspn(buffer,"\n")]='\0';
       //max-1代表字符串已经达到缓冲区的上限了，会有刚好满额的情况，所以并且max-2不存在换行符才判定溢出截断
       if(strlen(buffer)==(size_t)(max_len-1) && buffer[max_len-2]!='\n'){
        while(getchar()!='\n');
        printf("输入过长，请缩短后重新输入。\n");
        continue;
       }
       if(strlen(buffer)==0){
        printf("输入不能为空，请重新输入。\n");
        continue;
       }
       return 1;//返回成功值
    }
}

void add_contact(Contact **head){
    Contact *new_node=(Contact*)malloc(sizeof(Contact));
    if(new_node==NULL){
        printf("内存申请失败!\n");
        return;
    }
    if (!input_string("请输入姓名",new_node->name,sizeof(new_node->name))){
        free(new_node);
        return;
    }
    if(!input_string("请输入电话",new_node->phone,sizeof(new_node->phone))){
        free(new_node);
        return;
    }
    if(!input_string("请输入邮箱",new_node->email,sizeof(new_node->email))){
        free(new_node);
        return;
    }
    new_node->next=NULL;
    if(*head==NULL){
        *head=new_node;
    }else{
        Contact *p=*head;
        while(p->next!=NULL){
            p=p->next;
        }
            p->next=new_node;
    }
    printf("联系人 %s 添加成功！\n",new_node->name);
}

//strcmp-字符串比较专用
void delete_contact(Contact **head){
    if(*head==NULL){
        printf("通讯录为空，无法删除.\n");
        return;
    }
    char name[20];
    if(!input_string("请输入要删除的姓名",name,sizeof(name))) return;
    Contact *p= *head, *prev=NULL;
    while(p!=NULL){
        if(strcmp(p->name,name)==0){
            if(prev==NULL)
                *head=p->next;
            else
            prev->next=p->next;
            free(p);
            printf("已删除%s\n",name);
            return;
        }
        prev=p;
        p=p->next;
    }
    printf("未找到联系人：%s\n",name);
}

//sscanf-字符串转整数(字符串缓冲区, "%d", &整型变量)
void search_contact(Contact *head){
    if(head==NULL){
        printf("通讯录为空。\n");
        return;
    }
    int opt;
    char buf[20];
    char keyword[30];
    //安全输入之序号
    while(1){
        if(!input_string("按1-姓名 2-电话 3-邮箱 查找",buf,sizeof(buf)))return;
        if(sscanf(buf,"%d",&opt)!=1){
            printf("输入无效,请输入数字");
            continue;
        }
        if(opt>=1 && opt<=3){
        break;
        }
            printf("输入无效,请输入1 2 3 其中一个！\n");
    }
    
    //安全输入之关键词
    //strstr=string+string(在大字符串里查找小字符串)
    if(!input_string("请输入关键词",keyword,sizeof(keyword)))return;
    Contact *p=head;
    int found=0;//没找到为0，找到为1 
    while(p!=NULL){
        int match=0;//匹配上为1，没匹配上为0
        if(opt==1 && strstr(p->name,keyword)) match=1;
        if(opt==2 && strstr(p->phone,keyword)) match=1;
        if(opt==3 && strstr(p->email,keyword)) match=1;
        if(match){//非0即真
            printf("姓名：%s 电话：%s 邮箱：%s\n",p->name,p->phone,p->email);
            found=1;
        }
        p=p->next;
    }
    //非0即真，所以加个！取反,意为found==0
    if(!found)printf("未找到匹配项。\n");
}

void modify_contact(Contact *head){
    if(head==NULL){
        printf("通讯录为空。\n");
        return;
    }
    char name[20];
    if(!input_string("请输入要修改的联系人姓名",name,sizeof(name)))return;
    Contact *p=head;
    while(p!=NULL){
        if(strcmp(p->name,name)==0){
            printf("当前信息：电话=%s 邮箱=%s\n",p->phone,p->email);
            printf("新电话(回车跳过):");
            char buf[30];
            if(fgets(buf,sizeof(buf),stdin)!=NULL){
                //strcspn从buf里找到\n所在的下标位置将之改成\0--把fgets读到的回车符删掉
                //strlen(buf)求字符串的长度,如果用户输入新电话则长度>0,反之没输则长度=0
                //strcpy-复制覆盖内容(目标，来源)
                buf[strcspn(buf,"\n")]='\0';
                if(strlen(buf)>0)
                strcpy(p->phone,buf);
            }
            printf("新邮箱(回车跳过):");
            if(fgets(buf,sizeof(buf),stdin)!=NULL){
                buf[strcspn(buf,"\n")]='\0';
                if(strlen(buf)>0)
                strcpy(p->email,buf);
            }
            printf("修改成功!\n");
            return;
        }
        p=p->next;
    }
    printf("未找到%s\n",name);
}

// 显示所有联系人
void list_contacts(Contact *head) {
    if (head == NULL) {
        printf("通讯录是空的！\n");
        return;
    }
    printf("%-20s %-20s %-30s\n", "姓名", "电话", "邮箱");
    Contact *p = head;
    while (p != NULL) {
        printf("%-20s %-20s %-30s\n", p->name, p->phone, p->email);
        p = p->next;
    }
}


//strcmp按ASCLL码比大小,相当于首字母排序
    Contact *findMid(Contact *head){//找中点
        if(head==NULL)return head;
        Contact *slow=head;
        Contact *fast=head->next;
        while(fast!=NULL && fast->next!=NULL){
            slow=slow->next;
            fast=fast->next->next;
        }
        return slow;
    }
    Contact *mergeSort(Contact *head){//递归拆分
        if(head==NULL || head->next==NULL)return head;
        Contact *mid=findMid(head);//找中点
        Contact *left=head;//左半的起始位
        Contact *right=mid->next;//右半的起始位
        mid->next=NULL;//切断，变成两个独立链表
        left=mergeSort(left);//递归排左边
        right=mergeSort(right);//递归排右边
        return merge(left,right);//合并两个有序链表
    }
    Contact *merge(Contact *left,Contact *right){//合并有序链表
        if(left==NULL)return right;
        if(right==NULL)return left;
        Contact *result=NULL;//初始化
        if(strcmp(left->name,right->name)<=0){//返回的是相较更小的数
            result=left;
            result->next=merge(left->next,right);//按小到大的顺序合并同属递归
        }else{
            result=right;
            result->next=merge(left,right->next);
        }
        return result;

    }
      void sort_contacts(Contact **head){
        if(*head==NULL || (*head)->next==NULL){
            printf("无需排序.\n");
            return;
        }
        *head=mergeSort(*head);
        printf("已按姓名归并排序\n");
}
    

void free_list(Contact *head){
    Contact *p;
    while(head!=NULL){
        p=head;
        head=head->next;
        free(p);
    }
}

//文件保存类型有两种方式，这是用二进制方式写入
void save_to_file(Contact *head){
    FILE *fp=fopen("contacts.dat","wb");
    if(!fp){
        printf("无法打开文件保存！\n");
        return;
    }
    int count=0;//先统计一共有多少联系人
    Contact *p=head;
    while(p){
        count++;
        p=p->next;
    }
    //再把数量写入文件fwrite-(数据来源地址，每块的大小，块数量，文件指针)
    fwrite(&count,sizeof(int),1,fp);
    p=head;
    while(p){
        fwrite(p->name,sizeof(p->name),1,fp);
        fwrite(p->phone,sizeof(p->phone),1,fp);
        fwrite(p->email,sizeof(p->email),1,fp);
        p=p->next;
    }
    fclose(fp);
    printf("成功保存%d条记录。\n",count);
}

//"rb"二进制读取，fread-从文件里读取二进制数据(存放数据地址，块大小，读几块，文件指针)
void load_from_file(Contact **head){
    FILE *fp=fopen("contacts.dat","rb");
    if(!fp)return;
    int count;
    if(fread(&count,sizeof(int),1,fp)!=1){//如果没读到一块就失败
        fclose(fp);
        return;
    }
    //清空旧链表
    if(*head){
        free_list(*head);
        *head=NULL;
    }
    Contact *tail=NULL;
    int i;
    for(i=0;i<count;i++){
        Contact *new_node=(Contact*)malloc(sizeof(Contact));
        fread(new_node->name,sizeof(new_node->name),1,fp);
        fread(new_node->phone,sizeof(new_node->phone),1,fp);
        fread(new_node->email,sizeof(new_node->email),1,fp);
        new_node->next=NULL;
        if(*head==NULL){
            *head=new_node;
            tail=new_node;
        }else{
            tail->next=new_node;
            tail=new_node;
        }
    }
    fclose(fp);
    printf("从文件加载了%d条记录。\n",count);
}

int main(){
    Contact *head=NULL;
    load_from_file(&head);
    int choice;
    do{
        printf("\n=========通讯录管理系统========\n");
        printf("1.添加联系人\n");
        printf("2.删除联系人\n");
        printf("3. 查找联系人\n");
        printf("4. 修改联系人\n");
        printf("5. 显示全部联系人\n");
        printf("6. 按姓名排序\n");
        printf("0. 退出并保存\n");
        char buf[20];
        while(1){//为了防止遇到EOF,得加个choice=0,break合法退出循环
//不然stdin会使fgets都立即返回为空,continue会让程序一直重新输入
            if(!input_string("请选择",buf,sizeof(buf))){
                choice=0;
                break;
            }

            if(sscanf(buf,"%d",&choice)!=1){
            printf("输入无效，请输入数字！\n");
             continue;
            }
            if(choice>=0 && choice<=6){
            break;
            }
            printf("输入无效,请输入0~6之间的数字!\n");    
             
        }
       switch(choice){
        case 1: add_contact(&head);    break;
        case 2: delete_contact(&head); break;
        case 3: search_contact(head);  break;
        case 4: modify_contact(head);  break;
        case 5: list_contacts(head);   break;
        case 6: sort_contacts(&head);  break;
        case 0: save_to_file(head);    break;
        default: printf("无效选项。\n");
       }


    }while(choice!=0);
    free_list(head);
    return 0;
}