<xsl:stylesheet version="2.0"
	xmlns:xsl="http://www.w3.org/1999/XSL/Transform">
	<xsl:output method="html" omit-xml-declaration="yes" indent="no" />
	<xsl:template match="/">
		<HTML>
			<BODY>
				<table border="1">
					<tr>
						<td>Author</td>
						<td>Number of Execution Violations</td>
						<td>Number of Coding Standards Violations</td>
					</tr>
					<xsl:for-each select="./ResultsSession/Authors/Author">
						<xsl:variable name="auth" select="./@name"/>
						
						<xsl:variable name="author_exec_violations" 
							select="count(/ResultsSession/Exec/ExecViols/*[@auth=($auth)])"/>
						
						<xsl:variable name="author_cs_errors" 
							select="count(/ResultsSession/CodingStandards/StdViols/*[@auth=($auth) and not(@supp='true')])"/>
						<tr>
							<td>
								<xsl:value-of select="$auth" />
							</td>
							<td>
								<xsl:value-of select="$author_exec_violations" />
							</td>
							<td>
								<xsl:value-of select="$author_cs_errors" />
							</td>
						</tr>
					</xsl:for-each>
				</table>
			</BODY>
		</HTML>
	</xsl:template>
</xsl:stylesheet>

