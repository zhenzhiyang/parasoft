<xsl:stylesheet version="2.0"
	xmlns:xsl="http://www.w3.org/1999/XSL/Transform">
	<xsl:output method="text" omit-xml-declaration="yes" indent="no" />
	<xsl:template match="/">
		<xsl:text>Author,File,Line,Severity,Message</xsl:text>
                <xsl:text>&#x0a;</xsl:text>
		<xsl:for-each
			select="./ResultsSession/CodingStandards/StdViols/StdViol">
			<xsl:value-of select="./@auth" />
			<xsl:text>,</xsl:text>
			<xsl:value-of select="./@locFile" />
			<xsl:text>,</xsl:text>
			<xsl:value-of select="./@ln" />
			<xsl:text>,</xsl:text>
			<xsl:variable name="severity" select="./@sev" />
			<xsl:choose>
				<xsl:when test="$severity=1">
					<xsl:text>Severe Violation</xsl:text>
				</xsl:when>
				<xsl:when test="$severity=2">
					<xsl:text>Possible Severe Violation</xsl:text>
				</xsl:when>
				<xsl:when test="$severity=3">
					<xsl:text>Violation</xsl:text>
				</xsl:when>
				<xsl:when test="$severity=4">
					<xsl:text>Possible Violation</xsl:text>
				</xsl:when>
				<xsl:when test="$severity=5">
					<xsl:text>Informational</xsl:text>
				</xsl:when>
			</xsl:choose>
			<xsl:text>,</xsl:text>
			<xsl:value-of select="./@msg" />
			<xsl:text>&#x0a;</xsl:text>
		</xsl:for-each>
	</xsl:template>
</xsl:stylesheet>

