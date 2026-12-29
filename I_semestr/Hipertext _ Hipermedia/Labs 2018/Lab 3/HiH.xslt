<?xml version="1.0" encoding="utf-8"?>
<xsl:stylesheet version="1.0" xmlns:xsl="http://www.w3.org/1999/XSL/Transform"
    xmlns:msxsl="urn:schemas-microsoft-com:xslt" exclude-result-prefixes="msxsl"
>
    <xsl:output method="html" indent="yes"/>

	<xsl:template match="/">

		<html>
			<head>
				<meta charset="UTF-8" />
				<title>Hypertext &amp; hypermedia</title>
				<link rel="stylesheet" href="index.css" />
			</head>
			<body>
				<div id="wrapper">
					<header>
						<h1>Hypertext hypermedia</h1>

					<xsl:apply-templates select="course/information/media/image"/>	<!-- wywołanie szablonu pozwalającego na wyświetlenie obrazków z logo -->

					</header>

					<xsl:call-template name="menu"/><!-- menu do poruszania w obrębie strony -->


					<div id="content">
						<!-- a place for information about lecture, laboratory, project and links -->
						<h3 id="lecture">Lecture</h3>
						<p>
							Information about the lecture.
						</p>
            <xsl:for-each select="course/study[@kind='lecture']/activities/range/component">
              <xsl:sort select="." order="ascending"/>
              <xsl:number value="position()" format="1. "/>
              <xsl:value-of select="."/>
              <br/>
            
            </xsl:for-each>
						<!-- wyświetlenie informacji dotyczących wykładu -->
            <h3 id="laboratory">Laboratory</h3>
            <p>
              Information about the laboratory.
            </p>
            <xsl:apply-templates select="course/study[@kind='laboratory']/activities"/>

						<!-- wywołanie szablonu pozwalającego na wyświetlenie informacji dotyczących laboratorium -->
            <h3 id="project">Project</h3>
		        <p>
			       Information about the project.
		        </p>	
            <xsl:apply-templates select="course/study[@kind='project']"/>
						<!-- wywołanie szablonu pozwalającego na wyświetlenie informacji dotyczących projektu -->

						<h3 id="links">Additional information about HTML and XML</h3>
						<ul>
							<xsl:apply-templates select="course/information/links/link[1]"/><!-- wywołanie szablonu pozwalającego na wyświetlenie linków -->					
							<xsl:apply-templates select="course/information/links/link[2]"/>
						</ul>

					</div>
					<!-- end content -->
					<footer>
						<xsl:apply-templates select="course/author"/> <!-- wywołanie szablonu pozwalającego na wyświetlenie informacji o imieniu oraz nazwisku studenta -->
					</footer>
				</div>
				<!-- end wrapper -->
			</body>
		</html>

	</xsl:template>

	<xsl:template match="author">
		Copyright 2018, <xsl:value-of select="name"/><xsl:text> </xsl:text><xsl:value-of select="surname"/> , 31-10-2018 
	</xsl:template>
  
  <xsl:template match="link">
    <li>
      <a>
  <xsl:attribute name="href">
    <xsl:value-of select="@source"/>
  </xsl:attribute>
      <xsl:value-of select="."/>
    </a>
  </li>
  </xsl:template>
  
  <xsl:template match="image">
    <xsl:choose>
      <xsl:when test="contains(., 'logo ETI')">
        <img class="right">
          <xsl:attribute name="src">
            <xsl:value-of select="@source"/>
          </xsl:attribute>
        </img>
      </xsl:when>
    
    <xsl:otherwise>
        <img class="left">
          <xsl:attribute name="src">
            <xsl:value-of select="@source"/>
          </xsl:attribute>
        </img>
      </xsl:otherwise>
    </xsl:choose> 
    </xsl:template>
  
  <xsl:template match="activities">
    <xsl:number value="position()" format="1."/>
    <xsl:apply-templates select="topic"/>
    <xsl:apply-templates select="range"/>
  </xsl:template>
  
  <xsl:template match="topic">
    <xsl:value-of select="."/> 
  </xsl:template>
  
  <xsl:template match="component">
    <ul>
      <li>
        <xsl:value-of select="."/>
      </li>
    </ul>
  </xsl:template>

<!--
				<h3 id="lab">Laboratory</h3>
				<p>
				Information about the laboratory.
				</p>	
				<ol>
					<li>HTML + CSS</li>
						<ul>
							<li>structure of the page </li>
							<li>links </li>
							<li>forms </li>
							<li>css </li>
						</ul>

				</ol>
-->
<!--
		<h3 id="project">Project</h3>
		<p>
			Information about the project.
		</p>	
							
		<table style="width:50%; border: 5px solid red">
			<tr>
				<th>Title of the project</th>
				<th>Score</th>
			</tr>

		</table>
-->

<xsl:template name="menu">
		<nav id="in_menu">
			<dl>
				<dt>HiH</dt>
				<dd>
					<a href="#lecture">Lecture</a>
				</dd>
				<dd>
					<a href="#lab">Laboratory</a>
				</dd>
				<dd>
					<a href="#project">Project</a>
				</dd>
				<dd>
					<a href="#links">Links</a>
				</dd>
			</dl>
		</nav>	
  </xsl:template>
  
  <xsl:template match="study[@kind='project']">
   <table style="width:50%; border: 5px solid red">
      <tr>
        <th>Title of project</th>
        <th>Score</th>
      </tr> 
        <xsl:apply-templates select="activities" mode="table"/>
      </table>
  </xsl:template>
  
  <xsl:template match="activities" mode="table">
       <tr>
        <td><xsl:value-of select="topic"/></td>
        <td><xsl:value-of select="score"/></td>
      </tr></xsl:template>




</xsl:stylesheet>
