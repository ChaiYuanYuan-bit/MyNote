# **CSS入门**
1. CSS是指层叠样式表*（Cascading Style Sheets）,其描述了如何在屏幕、纸张和其他媒体上显示HTML元素。
2. CSS节省了大量工作，可以同时控制多张网页的布局。外部样式表存储在CSS文件中
3. *也成为级联样式表

## **CSS语法**
&emsp;CSS规则集由选择器和声明块组成：
```
        属性：值   属性：值
h1     {color:red font-size:14px;}
选择器    声明        声明
 ```
1. 声明器指向需要设置样式HTML元素
2. 声明块包括一条或多条用分号分隔的声明
3. 每条声明块包含一个CSS属性名和一个值，用冒号分隔
4. 声明用花括号包围

```
如：
        p{
            color:blue;
            text-align:left;
        } 
p是CSS中的选择器，它指向要设置样式的HTML元素：<p>

color是属性，red是属性值
```

## **CSS选择器**
&emsp;&emsp;CSS选择器用于查找或选取要设置样式的HTML元素。可以将CSS选择器分为五类：
[https://www.w3school.com.cn/css/css_selectors.asp](元素选择器)

1. 简单选择器：根据名称、id、类来选取元素
```
选择权限：id选择器>class选择器>标签选择器>通用选自其

（1）id 选择器，元素的id在页面中是唯一的，选择特定id的元素时使用#，后跟元素，如下：
    <style>
        #p1{
            color:red;
            text-align: center;
            padding: 20px;
        }
    </style>
    <body>
        <p id="p1">
            Here is p1
        </p>
    </body>

（2）class选择器，选择有特定class属性的HTML元素,class属性不唯一，如需选择拥有特定class的元素，使用句点(.)，后跟类名，如下：
 <style>
        .pclass1{
            color:orange;
            text-align: right;
        }
    </style>
    <body>
        <p class="pclass1">
            Here is p2
        </p>
        <p class="pclass1">
            Here is p3
        </p>
        <div class="pclass1">
            Here is div1
        </div>
    </body>
（3）标签选择器
    选择特定标签元素，如下：
    <style>
        p.pclass1{
            color:orange;
            text-align: right;
        }
    </style>
    <body>
        <p class="pclass1">
            Here is p2
        </p>
        <p class="pclass1">
            Here is p3
        </p>
    </body>

（4）通用选择器
通用选择器（*）选择页面上所有的HTML元素。
*{
    text-align:center;
    color:blue;
}
```

|选择器|例子|描述|
|------------|--------|---------------------|
|.class|.intro|选取所有class=“intro”的元素|
|#id|#firstname|选取id=“firstname的那个元素”|
|*|*|选择所有与阿努斯|
|element|p|选取所有`<p>`元素|
|element，element，...|div，p|选取所有`<div>`元素和`<p>`素|
2. 组合选择器：根据它们之间的特定关系来选取元素
3. 伪类选择器：根据特定状态选取元素
4. 伪元选择器：选择元素的一部分并设置其样式
5. 属性选择器：根据属性或属性值来选取元素
```
选择具有title属性的div元素
div[title]
        {
            color:purple;
            text-align: center;
        }
```
## **CSS注释**
&emsp;&emsp;位于`<style>`元素内的css注释，以`/*`开始，`*/`结尾。

## **CSS颜色**
1. RGB:`rbb（255,255,255）`

2. HEX:十六进制指定颜色`#FFFFFF `

3. HSL:色相、饱和度、明度指定颜色`hsl(0,100%,50%)`。色相时色轮上从0~360的度数。0是红色，120是绿色，240是蓝色。饱和度是一个百分比值，0%表示灰色阴影，100%表示全色。亮度也是百分比，0%是黑色，100%是白色，50%既不明也不暗。
4. a是透明度，如rgba(0,0,255,0.5)是一个半透明蓝色。hsla也是同理。
5. transparent 透明

## **CSS背景图片**
使用back-image属性指定用作原色的背景图片，url指定地址。
`body{background-image:url("car.png");}`

## **CSS边框**
&emsp;&emsp;border属性允许指定元素边框样式、宽度和颜色。
```
p{border:10px solid red;}
```

&emsp;&emsp;border-style属性指定要显示的边框类型:
1. doted 点线边框
2. dashed 虚线边框
3. solid 实线边框
4. double 双边框
border-style可以设置1~4个值（上边框，右边框，下边框，左边框）
```
p.mix{border-style:dotted dashed solid double}`
```
也可以设置单独边框样式：border-top-style,border-right-style,border-left-style,border-bottom-style

&emsp;&emsp;border-width属性指定要显示的边框宽度，宽度单位为（px,pt,cm,em），可有设置1~4个值（上，右，下，左）。

```
p.one{border-style:solid;border-width:25px 10px 4px 35px;}
```
也可以设置单独边框颜色：border-top-color,border-right-color,border-left-color,border-bottom-color

&emsp;&emsp;圆角边框属性border-radius
```
p{border-radius:5px;}
```

## **CSS外边距**
margin属性用于在任何定义的边框之外，为元素周围(上，右，下，左)创建空间。
```
p{margin:50px 20px 75px 100px;}
或者
p{
    margin-top:100px;
    margin-right:10px;
    margin-bottom:10px;
    margin-left:10px;
}
```
### **外边距合并**
&emsp;&emsp;外边距合并指的是当两个垂直外边距相遇时，它们将形成一个外边距，合并后的外边距的高度等于两个发生合并的外边距的高度中的较大者。

<div align=center width=500 height=250>
    <img src=外边距合并.png width=100% height=100%>
    <br/>
</div>

&emsp;&emsp;当一个元素包含在另一个元素中时（加入没有内边距或边框把外边距分隔开），它们的上边距或下边距会发生合并。

<div align=center width=500 height=250>
    <img src=外边距合并2.png width=100% height=100%>
    <br/>
</div>

&emsp;&emsp;假设有一个空元素，它由外编辑，但是没有边框或填充，这种情况下上外边距与下边距会发生合并。如果这个外边距遇到另一个元素的外边距，它还会发生合并。

<div align=center width=500 height=250>
    <img src=外边距合并3.png width=100% height=100%>
    <br/>
</div>

外边距合并的意义：
<div align=center width=500 height=250>
    <img src=外边距合并的意义.png width=100% height=100%>
    <br/>
</div>
<br/>

## **CSS盒子模型（Box Model）**
&emsp;&emsp;所有HTML元素可以看作一个盒子，在CSS中，“box model”这一术语是用来设计和布局时使用的。它包括：编剧、边框、填充、和实际内容。盒模型允许我们在其它元素和周围元素边框之间的空间放置元素。
<div align=center width=500 height=250>
    <img src=盒模型.png width=50% height=50%>
    <br/>
    盒模型
</div>
margin：外边框——清除边框外的区域，外边框是透明的。

border：边框——围绕在内边距和内容外的边框。

padding：内边距——清除内容周围的区域，内边距是透明的。

content：盒子的内容——显示文本和图像。

## **CSS文本**
1. 文本的对其方式
   
&emsp;&emsp;使用text-align属性设置水平对齐方式。
```
/*居中对齐*/
h1{
    text-align:center;
}
/*左对齐*/
h2{
    text-align:left;
}
/*右对齐*/
h3{
    text-align:fight;
}
```