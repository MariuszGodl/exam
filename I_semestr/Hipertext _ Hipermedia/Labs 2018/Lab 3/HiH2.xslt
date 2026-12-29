<?xml version="1.0" encoding="UTF-8"?>
<xsl:stylesheet xmlns:xsl="http://www.w3.org/1999/XSL/Transform" version="1.0">
<xsl:output method="xml" />
<xsl:template match="/">
	<xsl:element name="images">
		<xsl:apply-templates select="//image"/>
	</xsl:element>
  <xsl:element name="student">
    <xsl:apply-templates select="course/author"/>
  </xsl:element>
</xsl:template>

<xsl:template match="image">
	<xsl:element name="photo">
		<xsl:value-of select="@source" />
	</xsl:element>
</xsl:template>

  <xsl:template match="author">
    <xsl:attribute name="name">
      <xsl:value-of select="name"/>
    </xsl:attribute>
    <xsl:attribute name="surname">
      <xsl:value-of select="surname"/>
    </xsl:attribute>
  </xsl:template>

</xsl:stylesheet>
