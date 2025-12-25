<xsl:stylesheet version="2.0"
	xmlns:xsl="http://www.w3.org/1999/XSL/Transform">
	<xsl:output method="html" omit-xml-declaration="yes" indent="no" />
	<xsl:template match="/">
		<HTML>
			<BODY>
				<table border="1">
					<tr><td>Author</td><td>File</td><td>Line</td><td>Severity</td></tr>
					<xsl:for-each
						select="./ResultsSession/Exec/ExecViols/ExecViol">
						<tr>
							<td>
								<xsl:value-of select="./@auth" />
							</td>
							<td>
								<xsl:value-of select="./@locFile" />
							</td>
							<td>
								<xsl:value-of select="./@ln" />
							</td>
							<td>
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
							</td>			
						</tr>
					</xsl:for-each>
				</table>
			</BODY>
		</HTML>
	</xsl:template>
</xsl:stylesheet>

